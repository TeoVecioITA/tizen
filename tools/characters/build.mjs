// The characters a profile's picture can be chosen from: ten films, ten series, ten anime, each with up to ten characters.
// Made every week by .github/workflows/characters.yml into the branch "characters"; the app (src/ui/facepic.c) reads that one file.
// Addresses only, no picture is copied. Usage: node build.mjs <out file>
//
// films   Wikidata: the ones with the most Wikipedia editions among those with four pictured characters (never a real person); pictures from Wikipedia
// series  Cinemeta's most watched now; characters and pictures from TVmaze (CC BY-SA)
// anime   AniList's most popular
// {"v":1,"made":"2026-12-31","sets":[{"k":"film","t":[{"n":"The Godfather","l":{"it":"Il padrino"},"c":[{"n":"Vito Corleone","p":"https://...","s":"https://... (smaller)"}]}]}]}
import fs from 'node:fs';
const out = process.argv[2]; if (!out) { console.error('usage: node build.mjs <out file>'); process.exit(2); }
const TITLES = 10, CHARS = 10, LEAST = 4;
const LANGS = 'ar bg cs da de el es et fa fi fr he hi hr hu id it ja ko lt lv ms nl no pl pt pt-br ro ru sk sl sq sr sv th tr uk ur vi zh'.split(' ');
const wait = ms => new Promise(r => setTimeout(r, ms)), last = new Map();
// one request at a time to a site, the pause it asks for kept
async function get(u, body, gap = 600) {
  const host = new URL(u).host;
  for (let i = 1; ; i++) {
    const w = (last.get(host) || 0) + gap - Date.now(); if (w > 0) await wait(w); last.set(host, Date.now());
    let hold = 3000 * i, err;
    try { const r = await fetch(u, { method: body ? 'POST' : 'GET', headers: { 'User-Agent': 'StremioOrigin-characters/1.0', Accept: 'application/json', ...(body && { 'Content-Type': 'application/json' }) }, body: body && JSON.stringify(body), signal: AbortSignal.timeout(60000) });
      if (r.ok) return await r.json(); if (r.status === 404) return null; err = 'HTTP ' + r.status; hold = Math.max(hold, 1000 * (+r.headers.get('retry-after') || 0)); }
    catch (e) { err = e.message; }
    if (i === 5 || hold > 120000) throw Error(`${host}: ${err}`); console.log(`${host}: ${err}, again in ${hold / 1000} s`); await wait(hold); } }
const sparql = async q => (await get('https://query.wikidata.org/sparql?format=json&query=' + encodeURIComponent(q), null, 1500)).results.bindings;
const https = u => typeof u === 'string' && /^https:\/\/[^\s"<>\\]{4,480}$/.test(u);
const plain = s => String(s).replace(/ \((?!.*\().*\)$/, '').trim().slice(0, 60); // "Thor (Marvel Cinematic Universe)" is Thor
// a title taken unless it is another of one already in: two characters the same
function pick(list, max = TITLES) { const res = [], used = new Set();
  for (const t of list) { if (t.c.length < LEAST || t.c.filter(c => used.has(c.n)).length >= 2) continue; t.c = t.c.slice(0, CHARS); t.c.forEach(c => used.add(c.n)); res.push(t); if (res.length === max) break; } return res; }
const uniq = c => { const s = new Set(); return c.filter(x => https(x.p) && x.n && !s.has(x.n) && s.add(x.n)); };

async function films() {
  const rows = await sparql(`SELECT ?f ?fl ?n ?c ?cn ?t (SAMPLE(?s) AS ?se) WHERE { ?f wdt:P31 wd:Q11424; wikibase:sitelinks ?n. FILTER(?n > 55) { ?f wdt:P674 ?c } UNION { ?c wdt:P1441 ?f }
    ?c wikibase:sitelinks ?cn. FILTER NOT EXISTS { ?c wdt:P31 wd:Q5 } ?a schema:about ?c; schema:isPartOf <https://en.wikipedia.org/>; schema:name ?t. OPTIONAL { ?f wdt:P179 ?s } ?f rdfs:label ?fl FILTER(LANG(?fl) = 'en') } GROUP BY ?f ?fl ?n ?c ?cn ?t`);
  const F = new Map(), Q = new Map(); for (const b of rows) { const q = b.f.value.split('/').pop(); let f = F.get(q); if (!f) F.set(q, f = { q, n: b.fl.value, k: +b.n.value, s: b.se?.value, w: new Map() }); f.w.set(b.t.value, +b.cn.value); Q.set(b.t.value, b.c.value.split('/').pop()); }
  const seen = new Set(), list = [...F.values()].filter(f => f.w.size >= LEAST).sort((a, b) => b.k - a.k || (a.q < b.q ? -1 : 1)).filter(f => !f.s || (!seen.has(f.s) && seen.add(f.s))).slice(0, 60); // (one film a series)
  const of = new Map(), who = new Set(), ids = [...new Set(list.flatMap(f => [...f.w.keys()]).map(t => Q.get(t)))], qs = l => l.map(q => 'wd:' + q).join(' '), id = v => v.value.split('/').pop();
  for (let i = 0; i < ids.length; i += 250) for (const b of await sparql(`SELECT ?c ?k WHERE { VALUES ?c { ${qs(ids.slice(i, i + 250))} } ?c wdt:P31 ?k }`)) of.set(id(b.c), [...(of.get(id(b.c)) || []), id(b.k)]); // (Wikidata also lists places, peoples and things under "characters")
  const kinds = [...new Set([...of.values()].flat())].filter(k => /^Q\d+$/.test(k)), ok = new Set((await sparql(`SELECT DISTINCT ?k WHERE { VALUES ?k { ${qs(kinds)} } ?k wdt:P279* wd:Q95074 . hint:Prior hint:gearing "forward" }`)).map(b => id(b.k)));
  for (const [c, k] of of) if (k.some(x => ok.has(x) && x !== 'Q5')) who.add(c);
  for (const f of list) for (const t of [...f.w.keys()]) if (!who.has(Q.get(t))) f.w.delete(t);
  for (let i = list.length; i--;) if (list[i].w.size < LEAST) list.splice(i, 1);
  list.splice(30);
  for (const f of list) f.w = [...f.w].sort((a, b) => b[1] - a[1]).slice(0, 14).map(x => x[0]);
  const names = [...new Set(list.flatMap(f => f.w))], pic = new Map(), small = new Map(); // (the originals are asked for one at a time only, the chosen one: Wikimedia turns away many at once; a grid of them takes the thumbnails)
  for (const [px, into] of [[500, pic], [250, small]]) for (let i = 0; i < names.length; i += 50) {
    const d = await get(`https://en.wikipedia.org/w/api.php?action=query&format=json&formatversion=2&maxlag=5&prop=pageimages&piprop=thumbnail&pithumbsize=${px}&pilicense=any&titles=` + encodeURIComponent(names.slice(i, i + 50).join('|')), null, 2500);
    for (const p of d?.query?.pages || []) if (p.thumbnail && p.thumbnail.width >= 120 && p.thumbnail.height >= 0.6 * p.thumbnail.width) into.set(p.title, p.thumbnail.source.replace(/\?.*$/, '')); }
  console.log('films:', F.size, 'titles,', names.length, 'characters asked,', pic.size, 'with a picture');
  return pick(list.map(f => ({ q: f.q, n: f.n, c: uniq(f.w.map(t => ({ n: plain(t), p: pic.get(t), s: small.get(t) }))) }))); }

async function series() {
  const top = (await get('https://v3-cinemeta.strem.io/catalog/series/top.json')).metas.slice(0, 45), res = [];
  for (const m of top) { if (pick(res).length >= TITLES) break;
    const s = /^tt\d+$/.test(m.id) && await get('https://api.tvmaze.com/lookup/shows?imdb=' + m.id); if (!s || (s.type === 'Animation' && s.language === 'Japanese')) continue; // (an anime: in its own set)
    const cast = await get(`https://api.tvmaze.com/shows/${s.id}/cast`) || [];
    res.push({ i: m.id, n: s.name, c: uniq(cast.filter(x => x.character?.image).map(x => ({ n: plain(x.character.name), p: x.character.image.original || x.character.image.medium, s: x.character.image.medium }))) }); }
  console.log('series:', res.length, 'asked'); return pick(res); }

async function anime() {
  const q = `{ Page(perPage: 40) { media(type: ANIME, sort: POPULARITY_DESC, format: TV, isAdult: false) { id title { romaji english } characters(sort: [ROLE, FAVOURITES_DESC], perPage: 14) { edges { node { name { full } image { large } } } } } } }`;
  const d = await get('https://graphql.anilist.co', { query: q }); console.log('anime:', d.data.Page.media.length, 'asked');
  return pick(d.data.Page.media.map(m => ({ a: m.id, n: m.title.english || m.title.romaji, c: uniq(m.characters.edges.map(e => e.node).filter(x => !/default\.jpg/.test(x.image.large || '')).map(x => ({ n: plain(x.name.full), p: x.image.large }))) }))); }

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

const [f, s, a] = await Promise.all([films(), series(), anime()]);
for (const [k, l] of [['film', f], ['series', s], ['anime', a]]) { console.log(`${k}: ${l.length}`); for (const t of l) console.log('  ', t.n, '-', t.c.map(c => c.n).join(', ')); if (l.length < 6) throw Error(`only ${l.length} in ${k}: not published`); }
await names([...f, ...s, ...a]);
const set = (k, l) => ({ k, t: l.map(t => ({ n: t.n, ...(t.l && { l: t.l }), c: t.c.map(c => c.s && c.s !== c.p && https(c.s) ? c : { n: c.n, p: c.p }) })) });
const text = JSON.stringify({ v: 1, made: new Date().toISOString().slice(0, 10), sets: [set('film', f), set('series', s), set('anime', a)] });
fs.writeFileSync(out, text + '\n'); console.log((text.length / 1e3).toFixed(0), 'kB');
