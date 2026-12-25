"use strict";
const assert = require("node:assert/strict");
const { shortestAuditSpan: solve } = require("./solution");

function mediumTests(solve,assert){
  const fixed=[
    [[],[],[0,0]],[[],[1],[-1,-1]],[[1,2],[1,1],[-1,-1]],
    [[4,1,2,1,9],[1,1,2],[1,4]],[[1,2,9,1,2],[1,2],[0,2]],
    [[7,7,7],[7,7],[0,2]],[[0,-1,0],[-1,0],[0,2]],
    [[9,1,3,2,1,2],[1,2],[3,5]],[[1,3],[],[0,0]]
  ];
  for(const [a,b,e] of fixed)assert.deepEqual(solve(a,b),e);
  let seed=12502;function rand(n){seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;return (seed>>>0)%n;}
  function brute(a,b){
    if(!b.length)return [0,0];
    let ans=[-1,-1],best=Infinity;
    for(let l=0;l<a.length;l++)for(let r=l+1;r<=a.length;r++){
      const remain=b.slice();
      for(let i=l;i<r;i++){const j=remain.indexOf(a[i]);if(j>=0)remain.splice(j,1);}
      if(!remain.length&&r-l<best){best=r-l;ans=[l,r];}
    }
    return ans;
  }
  for(let t=0;t<500;t++){
    const a=Array.from({length:rand(17)},()=>rand(7)-3),b=Array.from({length:rand(7)},()=>rand(7)-3);
    assert.deepEqual(solve(a,b),brute(a,b));
  }
  assert.deepEqual(solve([...Array(199998).fill(3),1,2],[1,2]),[199998,200000]);
  assert.deepEqual(solve(Array(200000).fill(1),Array(100000).fill(1)),[0,100000]);
  return {fixed:fixed.length,random:500,stress:2};
}

console.log("PASS medium", mediumTests(solve, assert));
