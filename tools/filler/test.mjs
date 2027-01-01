import assert from 'node:assert'; import { ranges, join } from './build.mjs';
assert.equal(ranges([26, 97, 103, 101, 102, 97]), '26,97,101-103'); assert.equal(ranges([]), ''); assert.equal(ranges([1, 2]), '1-2');
const j = join([{ from: '2022-10-10', n: 13, f: [], r: [2] }, { from: '2004-10-05', n: 366, f: [33, 366], r: [] }]); assert.deepEqual(j, { n: 379, f: [33, 366], r: [368] }); console.log('filler: 4 checks passed');
