// The episodes of an anime that are not part of its story (filler) or only tell it again (recap), for the app's episode lists
// (src/core/filler.c). Made every week by .github/workflows/filler.yml into the branch "filler": one small file, no service asked from a TV.
// Usage: node build.mjs <out file> [how many anime]
//
// which ones   MyAnimeList's most popular series, through Jikan; each episode carries "filler" and "recap"
// other names  Fribb/anime-lists: the same anime in Kitsu, AniList and IMDb
// {"v":1,"a":[{"m":20,"k":11,"l":20,"i":"tt0409591","n":220,"f":"26,97,101-106","r":"..."}]}   n: how many episodes those numbers count
// An IMDb title can be several anime one after another (its seasons): "i" stands on the first, with the others' episodes counted on from it.
import fs from 'node:fs';
import { pathToFileURL } from 'node:url';
const wait = ms => new Promise(r => setTimeout(r, ms));
// 26,97,101-106
export function ranges(l) { const s = [...new Set(l)].sort((a, b) => a - b), o = []; for (let i = 0; i < s.length;) { let j = i; while (s[j + 1] === s[j] + 1) j++; o.push(i === j ? `${s[i]}` : `${s[i]}-${s[j]}`); i = j + 1; } return o.join(','); }
// one IMDb title's anime, oldest first: every episode's number in the whole
export function join(list) { let at = 0; const f = [], r = []; for (const a of [...list].sort((x, y) => (x.from || '9') < (y.from || '9') ? -1 : 1)) { a.f.forEach(e => f.push(at + e)); a.r.forEach(e => r.push(at + e)); at += a.n; } return { n: at, f, r }; }
const imdb = x => (Array.isArray(x) ? x : typeof x === 'string' ? x.split(',') : []).map(s => String(s).trim()).filter(s => /^tt\d{5,10}$/.test(s));
let last = 0;
async function get(u, gap) { for (let i = 1; ; i++) { const w = last + gap - Date.now(); if (w > 0) await wait(w); last = Date.now(); let err;
  try { const r = await fetch(u, { headers: { 'User-Agent': 'StremioOrigin-filler/1.0', Accept: 'application/json' }, signal: AbortSignal.timeout(40000) }); if (r.ok) return await r.json(); if (r.status === 404) return null; err = 'HTTP ' + r.status; } catch (e) { err = e.message; }
  if (i === 6) throw Error(`${new URL(u).host}: ${err}`); await wait(2500 * i); } }
async function main(out, most) {
  const J = 'https://api.jikan.moe/v4', top = new Map();
  for (let p = 1; top.size < most && p <= Math.ceil(most / 25) + 2; p++) for (const a of (await get(`${J}/top/anime?type=tv&filter=bypopularity&page=${p}`, 1100))?.data || []) if (top.size < most && a.mal_id > 0) top.set(a.mal_id, { m: a.mal_id, t: a.title, from: a.aired?.from?.slice(0, 10) || '' });
  const ids = await get('https://raw.githubusercontent.com/Fribb/anime-lists/master/anime-list-full.json', 0), by = new Map(), sib = new Map();
  for (const x of ids) { if (!(x.mal_id > 0)) continue; by.set(x.mal_id, x); if (String(x.type).toUpperCase() === 'TV') for (const t of imdb(x.imdb_id)) sib.set(t, [...(sib.get(t) || []), x.mal_id]); }
  console.log(top.size, 'anime,', by.size, 'known under other names'); if (top.size < most / 2 || by.size < 5000) throw Error('too few: the last list stays');
  // the other seasons of a title that is in: their episodes count too
  for (const m of [...top.keys()]) for (const t of imdb(by.get(m)?.imdb_id)) for (const o of sib.get(t) || []) if (!top.has(o) && (sib.get(t) || []).length <= 12) { const a = (await get(`${J}/anime/${o}`, 1100))?.data; if (a) top.set(o, { m: o, t: a.title, from: a.aired?.from?.slice(0, 10) || '' }); }
  let bad = 0; const t0 = Date.now();
  for (const a of top.values()) { a.n = 0; a.f = []; a.r = []; if (Date.now() - t0 > 40 * 60000) { a.no = 1; continue; }
    try { for (let p = 1; p <= 30; p++) { const d = await get(`${J}/anime/${a.m}/episodes?page=${p}`, 1100); for (const e of d?.data || []) { a.n = Math.max(a.n, e.mal_id); if (e.filler) a.f.push(e.mal_id); else if (e.recap) a.r.push(e.mal_id); } if (!d?.pagination?.has_next_page) break; } }
    catch (e) { a.no = 1; if (++bad > top.size / 10) throw e; } }
  const res = [], done = new Set();
  for (const a of top.values()) { if (a.no || !a.n || a.f.length > a.n * 0.9) continue; const x = by.get(a.m) || {}, o = { m: a.m, ...(x.kitsu_id > 0 && { k: x.kitsu_id }), ...(x.anilist_id > 0 && { l: x.anilist_id }), n: a.n, f: ranges(a.f), r: ranges(a.r) }; if (o.f || o.r) res.push(o); }
  for (const [t, l] of sib) { const g = l.map(m => top.get(m)); if (done.has(t) || g.some(a => !a || a.no || !a.n)) continue; done.add(t); const j = join(g); if (j.f.length || j.r.length) res.push({ i: t, n: j.n, f: ranges(j.f), r: ranges(j.r) }); }
  const size = JSON.stringify({ v: 1, a: res }); console.log(res.length, 'entries,', res.filter(x => x.i).length, 'by IMDb,', size.length, 'bytes,', bad, 'not answered');
  for (const t of ['tt0409591', 'tt0388629', 'tt0434665', 'tt0988824']) console.log(t, JSON.stringify(res.find(x => x.i === t) || null)?.slice(0, 220));
  if (res.length < 60) throw Error('too few: the last list stays'); fs.writeFileSync(out, size + '\n'); }
if (process.argv[1] && import.meta.url === pathToFileURL(process.argv[1]).href) { if (!process.argv[2]) { console.error('usage: node build.mjs <out file> [how many]'); process.exit(2); } await main(process.argv[2], +process.argv[3] || 400); }
