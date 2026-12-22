// Checks sets.json: the largest subset with no 4-term arithmetic progression has size exactly a.  node check.js [a ...]
// Method: list all 4-term progressions inside the set, then branch and bound from the right (best[i] = answer for elements with index >= i).
'use strict';
const S = require('./sets.json');
function alpha(A) {
  const n = A.length, pos = new Map(A.map((x, i) => [x, i])), P = Array.from({ length: n }, () => []);
  for (let i = 0; i < n; i++) for (let j = i + 1; j < n; j++) {
    const d = A[j] - A[i], k = pos.get(A[j] + d), l = pos.get(A[j] + 2 * d);
    if (k !== undefined && l !== undefined) P[l].push([i, j, k]);      // progression i<j<k<l, stored at its last element
  }
  const on = new Uint8Array(n), best = new Int32Array(n + 1); let nodes = 0;
  function rec(from, need) {
    nodes++; if (!need) return true;
    for (let x = from; x < n; x++) {
      if (best[x] < need) return false;
      let ok = true;
      for (const [i, j, k] of P[x]) if (on[i] && on[j] && on[k]) { ok = false; break; }
      if (!ok) continue;
      on[x] = 1; const r = rec(x + 1, need - 1); on[x] = 0;
      if (r) return true;
    }
    return false;
  }
  for (let i = n - 1; i >= 0; i--) { on[i] = 1; const up = rec(i + 1, best[i + 1]); on[i] = 0; best[i] = best[i + 1] + (up ? 1 : 0); }
  return [best[0], nodes];
}
const R = n => alpha(Array.from({ length: n }, (_, i) => i + 1))[0];
let bad = false; const want = process.argv.slice(2);
for (const a of Object.keys(S)) if (!want.length || want.includes(a)) {
  const A = S[a], t = Date.now(), N = A.length, inc = A.every((x, i) => !i || x > A[i - 1]), [v, nodes] = alpha(A), r = R(N);
  const ok = inc && v === +a && r > v; if (!ok) bad = true;
  console.log(`N=${N} largest 4-AP-free subset ${v}, interval of the same size ${r} ${ok ? 'OK' : 'FAIL'} nodes ${nodes} ${((Date.now() - t) / 1000).toFixed(1)}s`);
}
process.exit(bad ? 1 : 0);
