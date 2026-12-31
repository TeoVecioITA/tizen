# Where the face is in each character's picture, so that the app shows it well in its circle: "f": [x, y, z] added to each
# character of the list. x, y: the circle's centre, as parts of the picture's width and height; z: how much closer than the
# picture's short side (1: as wide as it). Drawings and photographs each have their own way of being found; where nothing is
# found, nothing is added and the app keeps its own framing.
# Usage: python frames.py <list> <the last list, for the frames it already knows> <YuNet model> <drawn faces' cascade>
import json, sys, time, urllib.request, urllib.parse
import cv2, numpy as np

path, last, yunet, drawn = sys.argv[1:5]
UA = {'User-Agent': 'StremioOrigin-characters/1.0'}
VERSION = 2  # another number: every frame found again

def fetch(url, tries=3):
    for i in range(tries):
        try:
            with urllib.request.urlopen(urllib.request.Request(url, headers=UA), timeout=30) as r: return r.read(20 << 20)
        except Exception as e:
            if i == tries - 1: print('  not read:', e)
            time.sleep(4 * (i + 1))

def load(url):
    b = fetch(url); im = cv2.imdecode(np.frombuffer(b, np.uint8), cv2.IMREAD_UNCHANGED) if b else None
    if im is None: return None
    if im.dtype != np.uint8: im = cv2.convertScaleAbs(im, alpha=1 / 256)
    if im.ndim == 2: im = cv2.cvtColor(im, cv2.COLOR_GRAY2BGR)
    if im.shape[2] == 4:  # cut out, on nothing: on grey, as faces are looked for
        a = im[:, :, 3:].astype(np.float32) / 255; im = (im[:, :, :3] * a + 128 * (1 - a)).astype(np.uint8)
    return im

def photo_faces(im):  # (x, y, w, h, how sure), in the picture's pixels
    h, w = im.shape[:2]; res = []
    k = 640 / max(w, h); s = cv2.resize(im, (max(32, round(w * k)), max(32, round(h * k))), interpolation=cv2.INTER_AREA if k < 1 else cv2.INTER_CUBIC)
    d = cv2.FaceDetectorYN.create(yunet, '', (s.shape[1], s.shape[0]), 0.6, 0.3, 50); _, f = d.detect(s)
    for r in (f if f is not None else []): res.append((r[0] / k, r[1] / k, r[2] / k, r[3] / k, float(r[14])))
    return res

cascade = cv2.CascadeClassifier(drawn)
def drawn_faces(im):
    h, w = im.shape[:2]; k = 480 / min(w, h); g = cv2.equalizeHist(cv2.cvtColor(cv2.resize(im, (round(w * k), round(h * k)), interpolation=cv2.INTER_CUBIC), cv2.COLOR_BGR2GRAY)); res = []
    for near, sure in ((5, .9), (2, .6)):
        for (x, y, fw, fh) in cascade.detectMultiScale(g, 1.05, near, minSize=(70, 70)): res.append((x / k, y / k, fw / k, fh / k, sure))
        if res: break
    return res

# the one the picture is of: the surest, the larger, the nearer to the middle and to the top
def best(faces, w, h, least):
    def score(f):
        x, y, fw, fh, p = f; cx = (x + fw / 2) / w; cy = (y + fh / 2) / h
        return p * (fw * fh / (w * h)) ** .35 * (1 - .5 * abs(cx - .5)) * (1.1 - .5 * cy)
    ok = [f for f in faces if f[3] >= least * min(w, h)]
    return max(ok, key=score) if ok else None

def frame(im, kind):
    h, w = im.shape[:2]; m = min(w, h); f = None; how = ''
    order = (('drawn', drawn_faces), ('photo', photo_faces)) if kind == 'anime' else (('photo', photo_faces), ('drawn', drawn_faces))
    for name, fn in order:
        f = best(fn(im), w, h, .3 if kind == 'anime' else .2 if name == 'drawn' else .06) # (an anime's are portraits: a small face in one is something else)
        if f: how = name; break
    if not f: return ([.5, round(min(.5 * w + .14 * w, h - .5 * w) / h, 3), 1], 'a guess') if kind == 'anime' and h > w else (None, 'none') # (the chin in: the top of these is hair)
    x, y, fw, fh, _ = f; size = max(fw, fh)
    side = size * (2.0 if how == 'photo' else 1.75)             # the head whole, some of the shoulders
    if kind == 'anime': side = max(side, m / 1.12)
    side = min(m, max(side, 150 if m >= 150 else m, m / 4))     # never so close that it blurs, never past the picture
    cx, cy = x + fw / 2, y + fh / 2 + size * (.04 if how == 'photo' else -.06)
    cx = min(max(cx, side / 2), w - side / 2); cy = min(max(cy, side / 2), h - side / 2)
    return [round(cx / w, 3), round(cy / h, 3), round(m / side, 2)], how

d = json.load(open(path, encoding='utf-8')); known = {}
try:
    o = json.load(open(last, encoding='utf-8'))
    if o.get('fv') == VERSION: known = {c['p']: c.get('f') for s in o['sets'] for t in s['t'] for c in t['c']}
except Exception as e: print('no last list:', e)
count = {}; at = {}
for s in d['sets']:
    for t in s['t']:
        for c in t['c']:
            if c['p'] in known: how = 'known'; f = known[c['p']]
            else:
                host = urllib.parse.urlparse(c['p']).netloc; time.sleep(max(0, at.get(host, 0) + (1.2 if 'wikimedia' in host else .35) - time.time())); at[host] = time.time()
                im = load(c['p']); f, how = frame(im, s['k']) if im is not None else (None, 'unread')
            if f: c['f'] = f
            count[(s['k'], how)] = count.get((s['k'], how), 0) + 1
            print(f"{s['k']:7}{how:7}{str(f):24}{c['n']}")
d['fv'] = VERSION; json.dump(d, open(path, 'w', encoding='utf-8'), ensure_ascii=False, separators=(',', ':')); print(count)
