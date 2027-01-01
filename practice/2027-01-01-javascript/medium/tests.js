"use strict";
const assert = require("node:assert/strict");
const { longestFeedSpan: solve } = require("./solution");

function mediumTests(solve,assert){
  const fixed=[
    [[],[],0,0],[[1],[5],4,0],[[1],[5],5,1],
    [[1,2,1,3],[1,1,1,1],10,3],
    [[1,2,3],[2,3,4],5,2],
    [[1,2,3],[1,100,1],2,1],
    [[1,1,1],[0,0,0],0,1],
    [[1,2,3],[0,0,0],0,3],
    [[1,2,1,3,4],[2,1,1,1,1],4,4],
    [[0,1,2],[1000000,1000000,1000000],3000000,3]
  ];
  for(const [a,c,b,x] of fixed)assert.deepEqual(solve(a,c,b),x);
  let seed=10102;function rand(n){seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;return (seed>>>0)%n;}
  function brute(a,c,b){
    let best=0;
    for(let i=0;i<a.length;i++){
      const used=new Set();let sum=0;
      for(let j=i;j<a.length;j++){
        if(used.has(a[j]))break;
        used.add(a[j]);sum+=c[j];if(sum>b)break;
        best=Math.max(best,j-i+1);
      }
    }
    return best;
  }
  for(let t=0;t<500;t++){
    const n=rand(25),a=Array.from({length:n},()=>rand(9)),c=Array.from({length:n},()=>rand(9)),b=rand(45);
    assert.deepEqual(solve(a,c,b),brute(a,c,b));
  }
  assert.deepEqual(solve(Array.from({length:200000},(_,i)=>i),Array(200000).fill(1000000),200000000000),200000);
  assert.deepEqual(solve(Array(200000).fill(3),Array(200000).fill(0),0),1);
  return {fixed:fixed.length,random:500,stress:2};
}

console.log("PASS medium", mediumTests(solve, assert));
