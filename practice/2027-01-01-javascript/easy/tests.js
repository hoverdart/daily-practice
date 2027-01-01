"use strict";
const assert = require("node:assert/strict");
const { mutualPairs: solve } = require("./solution");

function easyTests(solve,assert){
  const fixed=[
    [[],0],[[[1,2]],0],[[[1,2],[2,1]],1],
    [[[1,2],[1,2],[2,1],[2,1]],1],
    [[[1,1],[2,2],[2,1],[1,2]],1],
    [[[1,2],[2,3],[3,1]],0],
    [[[0,1],[1,0],[1,2],[2,1],[2,0],[0,2]],3],
    [[[1000000000,0],[0,1000000000]],1]
  ];
  for(const [e,x] of fixed)assert.deepEqual(solve(e),x);
  let seed=10101;function rand(n){seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;return (seed>>>0)%n;}
  for(let t=0;t<400;t++){
    const n=1+rand(9),e=Array.from({length:rand(45)},()=>[rand(n),rand(n)]);
    let expected=0;
    for(let a=0;a<n;a++)for(let b=a+1;b<n;b++)
      if(e.some(([u,v])=>u===a&&v===b)&&e.some(([u,v])=>u===b&&v===a))expected++;
    assert.deepEqual(solve(e),expected);
  }
  const e=[];for(let i=0;i<100000;i++){e.push([2*i,2*i+1],[2*i+1,2*i]);}
  assert.deepEqual(solve(e),100000);
  return {fixed:fixed.length,random:400,stress:1};
}

console.log("PASS easy", easyTests(solve, assert));
