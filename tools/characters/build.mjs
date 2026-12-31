// What the profiles' pictures are looked for in: ten films, ten series, ten anime and more to fall back on, each with its official
// artwork, never one with less than 1080 on its short side. tools/characters/faces.py then finds the faces in it and writes the list.
// Made every week by .github/workflows/characters.yml into the branch "characters"; the app (src/ui/facepic.c) reads that one file.
// Addresses only, no picture is copied. Usage: node build.mjs <out file>
//
// films   Wikidata: the ones with the most Wikipedia editions among those with four characters of their own (never a real person)
// series  Cinemeta's most watched now
// anime   AniList's most popular
// artwork Apple TV's public pages (which one is a title's: the branch trailer-pages), Metahub's backdrop, TVmaze (CC BY-SA)
// {"sets":[{"k":"film","t":[{"n":"The Godfather","l":{"it":"Il padrino"},"im":[{"u":"https://.../{w}x{h}.jpg","w":3840,"h":2160,"o":"apple"}]}]}]}
import fs from 'node:fs';
const out = process.argv[2]; if (!out) { console.error('usage: node build.mjs <out file>'); process.exit(2); }
const TITLES = 22, LEAST = 4, MIN = 1080; // (more titles than shown: some have no face in their artwork)
const PAGES = `https://raw.githubusercontent.com/${process.env.GITHUB_REPOSITORY || 'TeoVecioITA/tizen'}/trailer-pages/v1/`;
const LANGS = 'ar bg cs da de el es et fa fi fr he hi hr hu id it ja ko lt lv ms nl no pl pt pt-br ro ru sk sl sq sr sv th tr uk ur vi zh'.split(' ');
const wait = ms => new Promise(r => setTimeout(r, ms)), last = new Map();
// one request at a time to a site, the pause it asks for kept
async function get(u, body, gap = 600, text = false) {
  const host = new URL(u).host;
  for (let i = 1; ; i++) {
    const w = (last.get(host) || 0) + gap - Date.now(); if (w > 0) await wait(w); last.set(host, Date.now());
    let hold = 3000 * i, err;
    try { const r = await fetch(u, { method: body ? 'POST' : 'GET', headers: { 'User-Agent': 'StremioOrigin-characters/1.0', Accept: text ? '*/*' : 'application/json', ...(body && { 'Content-Type': 'application/json' }) }, body: body && JSON.stringify(body), signal: AbortSignal.timeout(60000) });
      if (r.ok) return await (text ? r.text() : r.json()); if (r.status === 404) return null; err = 'HTTP ' + r.status; hold = Math.max(hold, 1000 * (+r.headers.get('retry-after') || 0)); }
    catch (e) { err = e.message; }
    if (i === 5 || hold > 120000) throw Error(`${host}: ${err}`); console.log(`${host}: ${err}, again in ${hold / 1000} s`); await wait(hold); } }
const sparql = async q => (await get('https://query.wikidata.org/sparql?format=json&query=' + encodeURIComponent(q), null, 1500)).results.bindings;
const https = u => typeof u === 'string' && /^https:\/\/[^\s"<>\\]{4,480}$/.test(u);
const plain = s => String(s).replace(/ \((?!.*\().*\)$/, '').trim().slice(0, 60); // "Thor (Marvel Cinematic Universe)" is Thor
// a title taken unless it is another of one already in: two characters the same
function pick(list, max = TITLES) { const res = [], used = new Set();
  for (const t of list) { if (t.c.length < LEAST || t.c.filter(c => used.has(c.n)).length >= 2) continue; t.c.forEach(c => used.add(c.n)); res.push(t); if (res.length === max) break; } return res; }
const uniq = c => { const s = new Set(); return c.filter(x => x.n && !s.has(x.n) && s.add(x.n)); };

async function films() {
  const rows = await sparql(`SELECT ?f ?fl ?n ?c ?cn ?t (SAMPLE(?s) AS ?se) (SAMPLE(?im) AS ?i) WHERE { ?f wdt:P31 wd:Q11424; wdt:P345 ?im; wikibase:sitelinks ?n. FILTER(?n > 55) { ?f wdt:P674 ?c } UNION { ?c wdt:P1441 ?f }
    ?c wikibase:sitelinks ?cn. FILTER NOT EXISTS { ?c wdt:P31 wd:Q5 } ?a schema:about ?c; schema:isPartOf <https://en.wikipedia.org/>; schema:name ?t. OPTIONAL { ?f wdt:P179 ?s } ?f rdfs:label ?fl FILTER(LANG(?fl) = 'en') } GROUP BY ?f ?fl ?n ?c ?cn ?t`);
  const F = new Map(), Q = new Map(); for (const b of rows) { const q = b.f.value.split('/').pop(); let f = F.get(q); if (!f) F.set(q, f = { q, n: b.fl.value, k: +b.n.value, s: b.se?.value, i: b.i?.value, w: new Map() }); f.w.set(b.t.value, +b.cn.value); Q.set(b.t.value, b.c.value.split('/').pop()); }
  const seen = new Set(), list = [...F.values()].filter(f => f.w.size >= LEAST).sort((a, b) => b.k - a.k || (a.q < b.q ? -1 : 1)).filter(f => !f.s || (!seen.has(f.s) && seen.add(f.s))).slice(0, 60); // (one film a series)
  const of = new Map(), who = new Set(), ids = [...new Set(list.flatMap(f => [...f.w.keys()]).map(t => Q.get(t)))], qs = l => l.map(q => 'wd:' + q).join(' '), id = v => v.value.split('/').pop();
  for (let i = 0; i < ids.length; i += 250) for (const b of await sparql(`SELECT ?c ?k WHERE { VALUES ?c { ${qs(ids.slice(i, i + 250))} } ?c wdt:P31 ?k }`)) of.set(id(b.c), [...(of.get(id(b.c)) || []), id(b.k)]); // (Wikidata also lists places, peoples and things under "characters")
  const kinds = [...new Set([...of.values()].flat())].filter(k => /^Q\d+$/.test(k)), ok = new Set((await sparql(`SELECT DISTINCT ?k WHERE { VALUES ?k { ${qs(kinds)} } ?k wdt:P279* wd:Q95074 . hint:Prior hint:gearing "forward" }`)).map(b => id(b.k)));
  for (const [c, k] of of) if (k.some(x => ok.has(x) && x !== 'Q5')) who.add(c);
  for (const f of list) for (const t of [...f.w.keys()]) if (!who.has(Q.get(t))) f.w.delete(t);
  for (let i = list.length; i--;) if (list[i].w.size < LEAST) list.splice(i, 1);
  console.log('films:', F.size, 'titles,', list.length, 'with characters');
  return pick(list.map(f => ({ q: f.q, i: f.i, n: f.n, c: uniq([...f.w].sort((a, b) => b[1] - a[1]).slice(0, 14).map(x => ({ n: plain(x[0]) }))) }))); }

async function series() {
  const top = (await get('https://v3-cinemeta.strem.io/catalog/series/top.json')).metas.slice(0, 60), res = [];
  for (const m of top) { if (pick(res).length >= TITLES) break;
    const s = /^tt\d+$/.test(m.id) && await get('https://api.tvmaze.com/lookup/shows?imdb=' + m.id); if (!s || !['Scripted', 'Animation'].includes(s.type) || (s.type === 'Animation' && s.language === 'Japanese')) continue; // (an anime: in its own set)
    if ((m.genres || m.genre || []).includes('Biography') || /\b(true (story|events?)|real events?|unsolved murder|based on the (life|murder|case))\b/i.test(s.summary || '')) continue; // (real people's lives, and deaths, are no picture for a profile)
    const cast = await get(`https://api.tvmaze.com/shows/${s.id}/cast`) || [];
    res.push({ i: m.id, z: s.id, n: s.name, c: uniq(cast.filter(x => x.character?.name).map(x => ({ n: plain(x.character.name), p: x.character.image?.original }))) }); }
  console.log('series:', res.length, 'asked'); return pick(res); }

async function anime() {
  const q = `{ Page(perPage: 50) { media(type: ANIME, sort: POPULARITY_DESC, format: TV, isAdult: false) { id title { romaji english } synonyms characters(sort: [ROLE, FAVOURITES_DESC], perPage: 14) { edges { node { name { full } } } } } } }`;
  const d = await get('https://graphql.anilist.co', { query: q }); console.log('anime:', d.data.Page.media.length, 'asked');
  return pick(d.data.Page.media.map(m => ({ a: m.id, n: m.title.english || m.title.romaji, alt: [m.title.english, m.title.romaji, ...(m.synonyms || [])], c: uniq(m.characters.edges.map(e => ({ n: plain(e.node.name.full) }))) }))); }

// the titles in the app's languages, from Wikidata; without it they stay in English
async function names(all) {
  const id = v => v.value.split('/').pop();
  try {
    for (const [k, p] of [['i', 'P345'], ['a', 'P8729']]) { const l = all.filter(t => t[k]); if (l.length) // its Wikidata item; an anime's first season: the series it is of ("Attack on Titan", not "season 1 of ...")
      for (const b of await sparql(`SELECT ?v ?x ?s WHERE { VALUES ?v { ${l.map(t => `'${t[k]}'`).join(' ')} } ?x wdt:${p} ?v. OPTIONAL { ?x wdt:P179 ?s } }`)) { const t = l.find(x => String(x[k]) === b.v.value); if (t) t.q ||= id(k === 'a' && b.s ? b.s : b.x); } }
    const l = all.filter(t => t.q);
    for (const b of await sparql(`SELECT ?id ?n WHERE { VALUES ?id { ${l.map(t => 'wd:' + t.q).join(' ')} } ?id rdfs:label ?n FILTER(LANG(?n) IN (${LANGS.map(x => `'${x}'`).join(',')})) }`))
      for (const t of l) if (t.q === id(b.id)) { const n = plain(b.n.value), g = b.n['xml:lang']; if (n !== t.n) (t.l ||= {})[g === 'pt-br' ? 'pt-BR' : g] = n; } }
  catch (e) { console.log('::warning::titles in English only:', e.message); } }

// an anime at TVmaze, by its names: the drawn one, made in Japan (never the series with actors)
async function atTvmaze(t) { const k = s => String(s).toLowerCase().normalize('NFD').replace(/[^a-z0-9]+/g, '');
  for (const n of [...new Set(t.alt.slice(0, 2).filter(Boolean).flatMap(x => [plain(x), plain(x).split(': ')[0]]))].filter(x => k(x).length > 2)) { const mine = new Set(t.alt.map(x => k(plain(x || '')))), l = (await get('https://api.tvmaze.com/search/shows?q=' + encodeURIComponent(n)) || []).map(x => x.show).filter(x => x.type === 'Animation' && x.language === 'Japanese');
    const s = l.find(x => mine.has(k(x.name))) || l.find(x => k(x.name).startsWith(k(n)) || (k(x.name).length > 4 && k(n).startsWith(k(x.name)))); if (s) return s; } return null; }
// Apple's page of a title, from last week's list of them
const hash = k => { let h = 0x811c9dc5; for (const c of Buffer.from(k)) h = Math.imul(h ^ c, 0x01000193) >>> 0; return (h & 1023).toString(16).padStart(3, '0'); };
async function apple(id) { const l = await get(PAGES + hash(id) + '.txt', null, 100, true), m = l?.match(new RegExp(`^${id} ([ms]) (\\S+) (\\S+)$`, 'm')); if (!m) return [];
  for (const c of ['us', ...['gb', 'it', 'fr', 'de'].filter(x => m[3].match(/../g).includes(x))]) { const b = await get(`https://tv.apple.com/${c}/${m[1] === 'm' ? 'movie' : 'show'}/umc.cmc.${m[2]}`, null, 1500, true), d = b?.match(/<script[^>]*id="serialized-server-data"[^>]*>(.*?)<\/script>/s); if (!d) continue;
    const res = new Map(), add = x => { const u = x?.url || x?.template; if (typeof u === 'string' && /mzstatic\.com\/.*\{w\}x\{h\}/.test(u) && x.width && x.height) { const v = u.replace('{f}', 'jpg').replace(/\?.*$/, ''); if (!res.has(v)) res.set(v, { u: v, w: x.width, h: x.height, o: 'apple' }); } };
    const walk = (o, key) => { if (!o || typeof o !== 'object') return; if (Array.isArray(o)) { for (const x of o) walk(x, key); return; }
      if (key === 'artwork' && (o.wide || o.tall)) { add(o.wide); add(o.tall); } if (key === 'images') { add(o.contentImage); add(o.contentImageTall); } // (the page's own title, and its trailers'; the shelves of other titles have another shape)
      for (const [k, v] of Object.entries(o)) walk(v, k); };
    walk(JSON.parse(d[1]), ''); if (res.size) return [...res.values()]; }
  return []; }
async function artwork(t) { const im = [], soft = async (what, f) => { try { await f(); } catch (e) { console.log('  ', t.n, what, e.message); } };
  if (t.alt) await soft('TVmaze', async () => { const s = await atTvmaze(t); if (s) { t.z = s.id; t.i ||= s.externals?.imdb; } });
  if (/^tt\d+$/.test(t.i || '')) { await soft('Apple', async () => im.push(...await apple(t.i))); im.push({ u: `https://images.metahub.space/background/large/${t.i}/img`, w: 1920, h: 1080, o: 'metahub' }); }
  if (t.z) await soft('TVmaze', async () => { for (const x of (await get(`https://api.tvmaze.com/shows/${t.z}/images`) || []).filter(x => x.type === 'background' || x.type === 'poster').sort((a, b) => (a.type > b.type) - (a.type < b.type)).slice(0, 14)) { const r = x.resolutions?.original; if (r) im.push({ u: r.url, w: r.width, h: r.height, o: x.type }); } });
  for (const c of t.c.slice(0, 16)) if (https(c.p)) im.push({ u: c.p, w: 0, h: 0, o: 'portrait', n: c.n }); // (its size is seen when it is read)
  t.im = im.filter(x => https(x.u.replace(/[{}]/g, '')) && (!x.w || Math.min(x.w, x.h) >= MIN)); return t; }

const [f, s, a] = await Promise.all([films(), series(), anime()]);
for (const [k, l] of [['film', f], ['series', s], ['anime', a]]) { if (l.length < 10) throw Error(`only ${l.length} in ${k}`); }
await Promise.all([f, s, a].map(async l => { for (const t of l) await artwork(t); }));
for (const [k, l] of [['film', f], ['series', s], ['anime', a]]) for (const t of l) { const n = {}; for (const x of t.im) n[x.o] = (n[x.o] || 0) + 1; console.log(k.padEnd(7), t.n, t.i || '-', JSON.stringify(n)); }
await names([...f, ...s, ...a]);
fs.writeFileSync(out, JSON.stringify({ sets: [['film', f], ['series', s], ['anime', a]].map(([k, l]) => ({ k, t: l.map(t => ({ n: t.n, ...(t.l && { l: t.l }), im: t.im })) })) }) + '\n');
