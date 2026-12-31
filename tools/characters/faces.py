# The faces in the titles' official artwork, as pictures for a profile: where each is, the good ones only, each once.
# In: what build.mjs found. Out, the list the app reads (src/ui/facepic.c):
# {"v":2,"made":"2026-12-31","sets":[{"k":"film","t":[{"n":"The Godfather","l":{"it":"Il padrino"},"c":[{"n":"","p":"https://...","s":"https://... (smaller)","f":[x,y,z]}]}]}]}
# f: the circle's centre, as parts of the picture's width and height, and how much closer than its short side (1: as wide as it).
# n: who it is, where the picture says so (a character's own portrait); "" for the rest.
# A picture has at least 1080 on its short side and at least 400 across the circle: nothing grainy, neither chosen nor while choosing.
# Usage: python faces.py <in> <out> <YuNet> <SFace> <drawn faces' YOLO>
import json, sys, time, datetime, urllib.request
from concurrent.futures import ThreadPoolExecutor
import cv2, numpy as np, onnxruntime as ort

src, out, yunet, sface, yolo = sys.argv[1:6]
UA = {'User-Agent': 'StremioOrigin-characters/1.0'}
MIN, ACROSS, TITLES, CHARS, LEAST = 1080, 400, 10, 10, 2
TRUST = {'portrait': 1.15, 'apple': 1, 'metahub': .95, 'background': .85, 'poster': .6}  # (posters have words on them)
cv2.setNumThreads(4)
people = cv2.FaceRecognizerSF.create(sface, '')
drawn = ort.InferenceSession(yolo, providers=['CPUExecutionProvider']); drawnIn = drawn.get_inputs()[0].name

def sized(im, k): return im['u'].replace('{w}x{h}', f"{round(im['w'] * k)}x{round(im['h'] * k)}") if '{w}' in im['u'] else im['u']
def fetch(im):  # its pixels, or None
    k = min(1, 1620 / min(im['w'], im['h'])) if '{w}' in im['u'] else 1
    for i in range(3):
        try:
            with urllib.request.urlopen(urllib.request.Request(sized(im, k), headers=UA), timeout=30) as r: b = r.read(12 << 20)
            break
        except Exception as e:
            if getattr(e, 'code', 0) in (403, 404, 410) or i == 2: return None
            time.sleep(3 * (i + 1))
    if len(b) > 3 << 20 and '{w}' not in im['u']: return None  # (too much for a TV to fetch for one face)
    a = cv2.imdecode(np.frombuffer(b, np.uint8), cv2.IMREAD_COLOR)
    if a is None or (b[:4] == b'\x89PNG' and a.shape[0] * a.shape[1] > 2200000): return None
    h, w = a.shape[:2]
    if '{w}' in im['u']:
        if abs(w / h - im['w'] / im['h']) > .02: return None  # (another cut than was asked for)
    else: im['w'], im['h'] = w, h
    return a if min(im['w'], im['h']) >= MIN else None

def photo(a):  # x, y, w, h, how sure, how frontal, the detector's own row at the picture's size
    h, w = a.shape[:2]; k = min(1, 1100 / max(w, h)); s = cv2.resize(a, (round(w * k), round(h * k)), interpolation=cv2.INTER_AREA)
    _, f = cv2.FaceDetectorYN.create(yunet, '', (s.shape[1], s.shape[0]), .75, .3, 50).detect(s); res = []
    for r in (f if f is not None else []):
        eyes = (r[4] + r[6]) / 2; far = abs(r[4] - r[6]) + 1e-3; q = r.copy(); q[:14] /= k
        res.append((r[0] / k, r[1] / k, r[2] / k, r[3] / k, float(r[14]), max(.5, 1 - .5 * abs(r[8] - eyes) / far), q))
    return res
def drawings(a, least=.45):
    h, w = a.shape[:2]; k = 960 / max(w, h); nw, nh = round(w * k), round(h * k); W, H = (nw + 31) // 32 * 32, (nh + 31) // 32 * 32
    s = np.full((H, W, 3), 114, np.uint8); s[:nh, :nw] = cv2.resize(a, (nw, nh), interpolation=cv2.INTER_AREA)
    y = drawn.run(None, {drawnIn: s[:, :, ::-1].transpose(2, 0, 1)[None].astype(np.float32) / 255})[0][0]; y = y[:, y[4] >= least]; res = []
    if y.shape[1]:
        b = [[float(c[0] - c[2] / 2) / k, float(c[1] - c[3] / 2) / k, float(c[2]) / k, float(c[3]) / k] for c in y.T]
        for i in np.array(cv2.dnn.NMSBoxes(b, [float(c) for c in y[4]], least, .4)).flatten(): res.append((*b[i], float(y[4][i]), 1, None))
    return res

def again(c, how):  # looked at on its own, still a face, and in its middle (a hand on a wheel was one, small in a large picture)
    n = c.shape[0]; return any(abs(f[0] + f[2] / 2 - n / 2) < .22 * n and abs(f[1] + f[3] / 2 - n / 2) < .22 * n and f[4] >= (.8 if how == 'photo' else .5) and f[2] > .2 * n for f in (photo(c) if how == 'photo' else drawings(c)))
def cut(a, cx, cy, side, px):
    h, w = a.shape[:2]; x0, y0 = int(max(0, cx - side / 2)), int(max(0, cy - side / 2)); c = a[y0:int(min(h, y0 + side)), x0:int(min(w, x0 + side))]
    return cv2.resize(c, (px, px), interpolation=cv2.INTER_AREA if side > px else cv2.INTER_CUBIC)
def fine(c):  # how much there is in it that half its size would lose: a blurred or an enlarged one has little
    g = cv2.cvtColor(c, cv2.COLOR_BGR2GRAY).astype(np.float32); s = cv2.resize(cv2.resize(g, None, fx=.5, fy=.5, interpolation=cv2.INTER_AREA), (g.shape[1], g.shape[0]), interpolation=cv2.INTER_CUBIC)
    return float(np.abs(g - s).mean() / (g.std() + 8) * 100)

def faces(im, a, kind):
    h, w = a.shape[:2]; up = im['w'] / w; m = min(w, h); found = drawings(a) if kind == 'anime' else photo(a); how = 'drawn' if kind == 'anime' else 'photo'
    if not found and kind != 'anime' and im['o'] != 'portrait': found = drawings(a, .6); how = 'drawn'  # (a cartoon)
    res = []
    for x, y, fw, fh, sure, front, row in found:
        size = max(fw, fh); side = max(size * (2.05 if how == 'photo' else 1.95), ACROSS / up, m / 6)
        if side > size * 2.9 and im['o'] != 'portrait': continue      # (too small a face to be a good picture)
        side = min(side, m)
        if min(x, y, w - x - fw, h - y - fh) < -.08 * size: continue  # (cut by the picture's edge)
        cx, cy = x + fw / 2, y + fh / 2 + size * (.04 if how == 'photo' else -.08); gx, gy = min(max(cx, side / 2), w - side / 2), min(max(cy, side / 2), h - side / 2)
        if max(abs(gx - cx), abs(gy - cy)) > .3 * size: continue      # (it would sit at the side of its circle)
        if not again(cut(a, gx, gy, side, 400), how): continue
        big = side * up
        res.append(dict(im=im, f=[round(gx / w, 3), round(gy / h, 3), round(m / side, 2)], big=big, sure=sure, how=how, fine=fine(cut(a, x + fw / 2, y + fh / 2, size, 200)),
                        who=people.feature(people.alignCrop(a, row)) if row is not None else None, face=cv2.cvtColor(cut(a, x + fw / 2, y + fh / 2, size, 48), cv2.COLOR_BGR2GRAY), wide=cv2.cvtColor(cut(a, x + fw / 2, y + fh / 2, size * 1.5, 72), cv2.COLOR_BGR2GRAY),
                        good=TRUST[im['o']] * sure * front * min(1, big / 600) ** .4))
    return res
def same_spot(p, q):
    z = p['f'][2]; r = p['im']['w'] / p['im']['h']
    return p['im'] is q['im'] and ((p['f'][0] - q['f'][0]) ** 2 * max(1, r) ** 2 + (p['f'][1] - q['f'][1]) ** 2 * max(1, 1 / r) ** 2) ** .5 < .42 / min(z, q['f'][2])  # (two heads together: two circles of the same)
def same_art(p, q): return max(float(cv2.matchTemplate(cv2.resize(q['wide'], (n, n)), p['face'], cv2.TM_CCOEFF_NORMED).max()) for n in (62, 67, 72, 77, 84)) > .72
def same_one(p, q): return p['who'] is not None and q['who'] is not None and people.match(p['who'], q['who'], cv2.FaceRecognizerSF_FR_COSINE) > .4

def entry(p):
    im = p['im']; c = {'n': im.get('n', '')}
    if '{w}' in im['u']: # as large as it is needed, and one for the grid
        c['p'] = sized(im, min(1, max(480 / p['big'], MIN / min(im['w'], im['h'])))); c['s'] = sized(im, min(1, 200 / p['big']))
    else: c['p'] = im['u']
    c['f'] = p['f']; return c

d = json.load(open(src, encoding='utf-8')); sets = []; pool = ThreadPoolExecutor(6); t0 = time.time()
for s in d['sets']:
    ts = []
    for t in s['t']:
        if len(ts) == TITLES: break
        got = []; ims = t['im']
        for im, a in zip(ims, pool.map(fetch, ims)):
            if a is not None: got += faces(im, a, s['k'])
        got.sort(key=lambda p: -p['good']); own, more = [], []
        for p in got:
            if p['fine'] < 1.2 or any(same_spot(p, q) or same_art(p, q) or same_art(q, p) for q in own + more): continue
            (more if any(same_one(p, q) for q in own) else own).append(p)
        c = own[:CHARS]; c += more[:max(0, 4 - len(c))]     # (somebody twice only where there are few)
        print(f"{s['k']:7}{t['n'][:40]:41}{len(ims):3} pictures{len(got):4} faces{len(own):4} kept, {len(more)} more   " + ' '.join(f"{p['im']['o'][0]}{p['how'][0]}{round(p['big'])}/{p['fine']:.1f}" for p in c), flush=True)
        if len(c) >= LEAST: ts.append({'n': t['n'], **({'l': t['l']} if t.get('l') else {}), 'c': [entry(p) for p in c]})
    if len(ts) < 6: sys.exit(f"only {len(ts)} in {s['k']}: not published")
    sets.append({'k': s['k'], 't': ts})
json.dump({'v': 2, 'made': datetime.date.today().isoformat(), 'sets': sets}, open(out, 'w', encoding='utf-8'), ensure_ascii=False, separators=(',', ':'))
print(sum(len(t['c']) for s in sets for t in s['t']), 'pictures,', round(time.time() - t0), 's')
