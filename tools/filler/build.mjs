// The episodes of an anime that are not part of its story (filler), for the app's episode lists (src/core/filler.c).
// Made every week by .github/workflows/filler.yml into the branch "filler": one small file, no service asked from a TV.
// Usage: node build.mjs <out file>
//
// which episodes  AniFillerPedia (https://anifillerpedia.wiki), CC BY-NC-SA 4.0: read through its public API, a request a second; the file made here
//                 is under the same licence and says so
// other names     Fribb/anime-lists: the same anime in Kitsu, MyAnimeList and IMDb, and the season it is there
// {"v":1,"from":"…","a":[{"m":20,"k":11,"l":20,"i":"tt0409591","s":0,"o":0,"n":220,"f":"26,97,101-106"}]}
// n: how many episodes were looked at; s: its season under the IMDb title (0: its episodes counted from the first season on), o: how many episodes stand before it there
import fs from 'node:fs';
import { pathToFileURL } from 'node:url';
const wait = ms => new Promise(r => setTimeout(r, ms));
// 26,97,101-103
export function ranges(l) { const s = [...new Set(l)].sort((a, b) => a - b), o = []; for (let i = 0; i < s.length;) { let j = i; while (s[j + 1] === s[j] + 1) j++; o.push(i === j ? `${s[i]}` : `${s[i]}-${s[j]}`); i = j + 1; } return o.join(','); }
// where an anime stands under its IMDb title
export function place(x) { const t = [].concat(x?.imdb_id || []).find(s => /^tt\d{5,10}$/.test(s)); if (!t) return {}; const s = x.season?.tvdb ?? x.season?.tmdb, o = x.episode_offset?.tvdb ?? 0;
  if (x.season && x.season.tvdb === undefined) return { i: t, s: 0, o: 0 }; return s === 0 ? {} : { i: t, s: s || 0, o }; } // (a season known to one side alone: the whole, counted; specials: left out)
export function entry(a, x, eps) { const f = eps.filter(e => e.status === 'filler').map(e => e.episode_number), n = Math.max(0, ...eps.map(e => e.episode_number)); if (!f.length || f.length > n * 0.9) return null;
  const m = a.mal_id || x?.mal_id, l = a.anilist_id || x?.anilist_id; return { ...(m > 0 && { m }), ...(x?.kitsu_id > 0 && { k: x.kitsu_id }), ...(l > 0 && { l }), ...place(x), n, f: ranges(f) }; }
let last = 0;
async function get(u, gap) { for (let i = 1; ; i++) { const w = last + gap - Date.now(); if (w > 0) await wait(w); last = Date.now(); let err;
  try { const r = await fetch(u, { headers: { 'User-Agent': 'StremioOrigin-filler/1.0', Accept: 'application/json' }, signal: AbortSignal.timeout(40000) }); if (r.ok) return await r.json(); if (r.status === 404) return null; err = 'HTTP ' + r.status; } catch (e) { err = e.message; }
  if (i === 5) throw Error(`${new URL(u).host}: ${err}`); await wait(2500 * i); } }
async function main(out) {
  const A = 'https://anifillerpedia.wiki/api/v1', all = []; for (let o = 0, t = 1; o < t && o < 5000; o += 100) { const d = await get(`${A}/series?limit=100&offset=${o}`, 1000); t = d.total; all.push(...d.items); }
  const ids = await get('https://raw.githubusercontent.com/Fribb/anime-lists/master/anime-list-full.json', 0), mal = new Map(), ani = new Map(); for (const x of ids) { if (x.mal_id > 0) mal.set(x.mal_id, x); if (x.anilist_id > 0) ani.set(x.anilist_id, x); }
  console.log(all.length, 'anime looked into,', mal.size, 'known under other names'); if (all.length < 50 || mal.size < 5000) throw Error('too few: the last list stays');
  const res = []; for (const a of all) { const e = entry(a, mal.get(a.mal_id) || ani.get(a.anilist_id), (await get(`${A}/series/${a.id}/episodes`, 1000)) || []); if (e) res.push(e); }
  const s = JSON.stringify({ v: 1, from: 'AniFillerPedia (https://anifillerpedia.wiki), CC BY-NC-SA 4.0. Changed: only the filler episodes, as ranges, with the ids of Fribb/anime-lists', a: res });
  console.log(res.length, 'with filler,', res.filter(x => x.i).length, 'by IMDb,', s.length, 'bytes'); for (const m of [20, 1735, 21, 269, 6702]) console.log(JSON.stringify(res.find(x => x.m === m) || null).slice(0, 220));
  if (res.length < 40) throw Error('too few: the last list stays'); fs.writeFileSync(out, s + '\n'); }
if (process.argv[1] && import.meta.url === pathToFileURL(process.argv[1]).href) { if (!process.argv[2]) { console.error('usage: node build.mjs <out file>'); process.exit(2); } await main(process.argv[2]); }
