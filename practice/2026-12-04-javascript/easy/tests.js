"use strict";
const assert = require("node:assert/strict");
const { prefixLoads: solve } = require("./solution");

function easyTests(solve,assert) {
  const fixed=[
    [[],["","a"],[0,0]],
    [["","a","ab","ab","b"],["","a","ab","abc","b","z"],[5,3,2,0,1,0]],
    [["abc","ab","a"],["abc","ab","a",""],[1,2,3,3]],
    [["z","z"],["z","zz","z"],[2,0,2]],
    [[""],["","a"],[1,0]],
    [["abc"],[],[]]
  ];
  for(const [w,q,e] of fixed) assert.deepEqual(solve(w,q),e);
  let seed=20261204;
  function rand(k){seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;return (seed>>>0)%k;}
  function word(){return Array.from({length:rand(9)},()=>String.fromCharCode(97+rand(4))).join("");}
  for(let t=0;t<1200;t++){
    const w=Array.from({length:rand(40)},word), q=Array.from({length:rand(30)},word);
    assert.deepEqual(solve(w,q),q.map(p=>w.filter(s=>s.startsWith(p)).length));
  }
  const w="a".repeat(100000);
  assert.deepEqual(solve([w],[w,w+"b","",w.slice(0,50000)]),[1,0,1,1]);
  assert.deepEqual(solve(Array(50000).fill("audit"),Array(50000).fill("au")),Array(50000).fill(50000));
  return {fixed:fixed.length,random:1200,stress:2};
}

console.log("PASS easy", easyTests(solve, assert));
