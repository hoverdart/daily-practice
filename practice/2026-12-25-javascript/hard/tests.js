"use strict";
const assert = require("node:assert/strict");
const { alternatingDispatch: solve } = require("./solution");

function hardTests(solve,assert){
  const fixed=[
    [1,[],0,[0]],[3,[],1,[-1,0,-1]],
    [3,[[0,1,0],[1,2,0]],0,[0,1,-1]],
    [3,[[0,1,0],[1,2,1]],0,[0,1,2]],
    [4,[[0,1,0],[0,2,1],[2,1,0],[1,3,0],[1,1,1]],0,[0,1,1,3]],
    [4,[[0,1,0],[0,2,0],[2,1,1],[1,3,0]],0,[0,1,1,3]],
    [3,[[0,1,1],[0,1,0],[1,2,0],[2,0,1]],0,[0,1,2]],
    [3,[[2,1,1],[1,0,0]],2,[2,1,0]]
  ];
  for(const [n,e,s,a] of fixed)assert.deepEqual(solve(n,e,s),a);
  let seed=12503;function rand(n){seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;return (seed>>>0)%n;}
  function brute(n,edges,s){
    const d=Array.from({length:n},()=>[Infinity,Infinity]);d[s]=[0,0];
    for(let i=0;i<2*n;i++){
      let changed=false;
      for(const [u,v,c] of edges){
        if(d[u][1-c]+1<d[v][c]){d[v][c]=d[u][1-c]+1;changed=true;}
      }
      if(!changed)break;
    }
    return d.map(x=>Math.min(...x)).map(x=>Number.isFinite(x)?x:-1);
  }
  for(let t=0;t<400;t++){
    const n=1+rand(10),edges=Array.from({length:rand(40)},()=>[rand(n),rand(n),rand(2)]),s=rand(n);
    assert.deepEqual(solve(n,edges,s),brute(n,edges,s));
  }
  const n=100000,edges=Array.from({length:n-1},(_,i)=>[i,i+1,i%2]);
  assert.deepEqual(solve(n,edges,0),Array.from({length:n},(_,i)=>i));
  return {fixed:fixed.length,random:400,stress:1};
}

console.log("PASS hard", hardTests(solve, assert));
