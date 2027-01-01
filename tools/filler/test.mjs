import assert from 'node:assert'; import { ranges, place, entry } from './build.mjs';
assert.equal(ranges([26, 97, 103, 101, 102, 97]), '26,97,101-103'); assert.equal(ranges([]), ''); assert.equal(ranges([1, 2]), '1-2');
assert.deepEqual(place({ imdb_id: ['tt0434665'], season: { tmdb: 1 } }), { i: 'tt0434665', s: 0, o: 0 }); // Bleach: many seasons there, one here
assert.deepEqual(place({ imdb_id: ['tt1528406'], episode_offset: { tvdb: 175 } }), { i: 'tt1528406', s: 0, o: 175 });
assert.deepEqual(place({ imdb_id: ['tt0434665'], season: { tvdb: 17, tmdb: 2 }, episode_offset: { tvdb: 13, tmdb: 13 } }), { i: 'tt0434665', s: 17, o: 13 });
assert.deepEqual(place({ imdb_id: ['tt0131179'], season: { tvdb: 0, tmdb: 0 } }), {}); assert.deepEqual(place(undefined), {});
const E = (n, ...f) => Array.from({ length: n }, (_, i) => ({ episode_number: i + 1, status: f.includes(i + 1) ? 'filler' : i ? 'canon' : 'mixed' }));
assert.deepEqual(entry({ mal_id: 20, anilist_id: 20 }, { kitsu_id: 11, imdb_id: ['tt0409591'] }, E(30, 26, 27)), { m: 20, k: 11, l: 20, i: 'tt0409591', s: 0, o: 0, n: 30, f: '26-27' });
assert.equal(entry({ mal_id: 1 }, null, E(5)), null); assert.equal(entry({ mal_id: 1 }, null, []), null); console.log('filler: 11 checks passed');
