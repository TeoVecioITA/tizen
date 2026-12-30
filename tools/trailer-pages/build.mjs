// The list behind the trailers in the viewer's language: which public Apple TV page is a title's, by its name.
// Made from the sitemaps Apple publishes for programs to read (its search is off limits to them: robots.txt), by
// .github/workflows/trailer-pages.yml, every week, into the branch trailer-pages. Usage: node build.mjs <out folder> [last week's folder]
//
// <out>/xxx.txt, xxx = the name's key hashed (FNV-1a, 10 bits): "key m|s id countries" a line, e.g.
//   theodyssey m 6eajl34lcx7px4ru72dciw40r defrit
// and the same under its IMDb id where Wikidata knows both ("tt1375666 m 6loas... defrit"), so that the TV asks nobody else.
// The app (src/core/trlang.c: trl_key, trl_list_file) makes the same keys. Same names are many: it checks the page's year and director.
import zlib from 'node:zlib'; import fs from 'node:fs'; import path from 'node:path'; import { promisify } from 'node:util';
const gunzip = promisify(zlib.gunzip), out = process.argv[2]; if (!out) { console.error('usage: node build.mjs <out folder>'); process.exit(2); }
const STORES = new Set('us it fr es mx de pt br ae tr pl nl gr ro se il in jp kr tw dk fi no hu cz sk bg ua hr id vn'.split(' ')); // the countries the app asks
const NAMES = new Set('us gb ca au it fr es mx de at pt br nl se dk no pl'.split(' '));                                          // whose names of a title count
const SPECIAL = { 'ß': 'ss', 'æ': 'ae', 'œ': 'oe', 'ø': 'o', 'ł': 'l', 'đ': 'd', 'ð': 'd', 'þ': 'th', 'ı': 'i', 'ħ': 'h' };
export const key = s => s.toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g, '').replace(/[ßæœøłđðþıħ]/g, c => SPECIAL[c]).replace(/[^\x00-\x7f]/g, '')
  .replace(/['’]/g, '').split(/[^a-z0-9]+/).filter(w => w && w !== 'and').join('').slice(0, 80);
export const file = k => { let h = 0x811c9dc5; for (const c of Buffer.from(k)) h = Math.imul(h ^ c, 0x01000193) >>> 0; return (h & 1023).toString(16).padStart(3, '0'); };

const wait = ms => new Promise(r => setTimeout(r, ms));
async function get(u) { // a file that will not come after five tries ends it all: last week's list is better than half a list
  for (let i = 1; ; i++) try { const r = await fetch(u, { headers: { 'User-Agent': 'StremioOrigin-trailer-pages/1.0' }, signal: AbortSignal.timeout(60000) }); if (!r.ok) throw Error('HTTP ' + r.status);
    const b = Buffer.from(await r.arrayBuffer()); return (b[0] === 0x1f ? await gunzip(b) : b).toString('latin1'); }
  catch (e) { if (i === 5) throw Error(`${u}: ${e.message}`); await wait(2000 * i * i); } }

const T = new Map(); // id -> { k, in: countries, names: keys }
const own = s => Buffer.from(s, 'latin1').toString('latin1'); // a copy: a piece cut out of a file keeps all 40 MB of it in memory
const named = slug => { try { slug = decodeURIComponent(slug); } catch {} return own(key(slug)); };
for (const [kind, k] of [['original-show', 's'], ['original-movie', 'm'], ['show', 's'], ['movie', 'm']]) { // (Apple's own are in lists of their own)
  const list = [...(await get(`https://tv.apple.com/sitemaps_tv_index_${kind}_1.xml`)).matchAll(/<loc>(https:\/\/tv\.apple\.com\/[^<]+)<\/loc>/g)].map(m => m[1]); if (list.length < 5) throw Error(`${kind}: only ${list.length} files`);
  const todo = list.slice(0, +process.env.ONLY || list.length), re = new RegExp(`tv\\.apple\\.com/([a-z]{2})/${kind.replace('original-', '')}/([^"/<?]+)/umc\\.cmc\\.([a-z0-9]{1,40})(?=["<?])`, 'g');
  await Promise.all(Array.from({ length: 4 }, async () => { for (let u; (u = todo.shift());) for (const [, c, slug, id] of (await get(u)).matchAll(re)) {
    const st = STORES.has(c), nm = NAMES.has(c); if (!st && !nm) continue; let t = T.get(id); if (!t) T.set(own(id), t = { k, in: new Set(), names: new Set(), last: '' });
    if (st) t.in.add(own(c)); if (nm && slug !== t.last) { t.last = own(slug); const x = named(slug); if (x) t.names.add(x); } } }));
  console.log(kind, list.length, 'files,', T.size, 'titles so far,', (process.memoryUsage().rss / 1e6).toFixed(0), 'MB of memory'); }
if (!process.env.ONLY && T.size < 100000) throw Error(`only ${T.size} titles: not published`);

// Wikidata's IMDb id -> page. When it does not answer, last week's are kept
const sparql = async p => { const u = 'https://query.wikidata.org/sparql?format=json&query=' + encodeURIComponent(`SELECT ?i ?a WHERE { ?x wdt:${p} ?a; wdt:P345 ?i }`);
  return JSON.parse(Buffer.from(await get(u), 'latin1').toString('utf8')).results.bindings.map(b => [b.i.value, b.a.value]); };
let known = []; const last = process.argv[3];
try { for (const p of ['P9586', 'P9751']) known.push(...await sparql(p)); if (known.length < 5000 && !process.env.ONLY) throw Error(`only ${known.length}`); }
catch (e) { console.log('::warning::Wikidata:', e.message); known = [];
  if (last && fs.existsSync(last)) for (const f of fs.readdirSync(last)) for (const m of fs.readFileSync(path.join(last, f), 'utf8').matchAll(/^(tt\d+) [ms] ([a-z0-9]+) /gm)) known.push([m[1], 'umc.cmc.' + m[2]]); }
let byId = 0; for (const [i, a] of known) { const t = /^tt\d{5,10}$/.test(i) && T.get(a.replace('umc.cmc.', '')); if (t) { t.names.add(i); byId++; } }
console.log(known.length, 'known to Wikidata,', byId, 'of them in the list');

const files = Array.from({ length: 1024 }, () => []); let lines = 0;
for (const [id, t] of T) { if (!t.in.size || (t.in.size === 1 && t.in.has('us'))) continue; /* (sold in the US alone: in English, which IMDb has) */ 
  for (const x of t.names) { files[parseInt(file(x), 16)].push(`${x} ${t.k} ${id} ${[...t.in].sort().join('')}\n`); lines++; } }
fs.mkdirSync(out, { recursive: true }); let bytes = 0, max = 0;
files.forEach((l, i) => { const s = l.sort().join(''); bytes += s.length; max = Math.max(max, s.length); fs.writeFileSync(path.join(out, i.toString(16).padStart(3, '0') + '.txt'), s); });
console.log(`${T.size} titles, ${lines} names, ${(bytes / 1e6).toFixed(1)} MB, largest file ${(max / 1e3).toFixed(0)} kB`);
