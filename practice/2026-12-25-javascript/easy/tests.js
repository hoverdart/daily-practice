"use strict";
const assert = require("node:assert/strict");
const { cancelSignals: solve } = require("./solution");

function easyTests(solve,assert){
  const fixed=[[[],[]],[[1],[1]],[[1,1],[]],[[1,2,2,1],[]],[[1,2,1],[1,2,1]],[[0,0,-1,-1,0],[0]],[[2,2,2],[2]]];
  for(const [a,e] of fixed)assert.deepEqual(solve(a),e);
  let seed=12501;function rand(n){seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;return (seed>>>0)%n;}
  for(let t=0;t<300;t++){
    const a=Array.from({length:rand(35)},()=>rand(7)-3),b=a.slice();
    for(let i=0;i+1<b.length;){if(b[i]===b[i+1]){b.splice(i,2);i=0;}else i++;}
    assert.deepEqual(solve(a),b);
  }
  assert.deepEqual(solve(Array.from({length:200000},(_,i)=>i%2)),Array.from({length:200000},(_,i)=>i%2));
  assert.deepEqual(solve(Array(200000).fill(0)),[]);
  return {fixed:fixed.length,random:300,stress:2};
}

console.log("PASS easy", easyTests(solve, assert));
