"use strict";
const assert = require("node:assert/strict");
const { shortestRouteCounts: solve } = require("./solution");

function hardTests(solve,assert){
  const fixed=[
    [1,[],0,[[0,1]]],
    [3,[],1,[[-1,0],[0,1],[-1,0]]],
    [4,[[0,1],[0,2],[1,3],[2,3]],0,[[0,1],[1,1],[1,1],[2,2]]],
    [4,[[0,1],[1,2],[2,0],[0,2],[2,3]],0,[[0,1],[1,1],[1,1],[2,1]]],
    [3,[[0,0],[0,1],[1,1],[1,2],[2,0]],0,[[0,1],[1,1],[2,1]]],
    [4,[[3,2],[3,1],[1,0],[2,0],[0,3]],3,[[2,2],[1,1],[1,1],[0,1]]]
  ];
  for(const [n,e,s,x] of fixed)assert.deepEqual(solve(n,e,s),x);
  let seed=10103;function rand(n){seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;return (seed>>>0)%n;}
  function brute(n,e,s){
    const best=Array(n).fill(Infinity),counts=Array(n).fill(0);
    function dfs(u,visited,d){
      if(d<best[u]){best[u]=d;counts[u]=1;}
      else if(d===best[u]) counts[u]++;
      for(const [a,b] of e)if(a===u&&!visited.has(b)){
        visited.add(b);dfs(b,visited,d+1);visited.delete(b);
      }
    }
    dfs(s,new Set([s]),0);
    return best.map((d,i)=>d===Infinity?[-1,0]:[d,counts[i]]);
  }
  for(let t=0;t<400;t++){
    const n=1+rand(7),e=[];for(let a=0;a<n;a++)for(let b=0;b<n;b++)if(rand(4)===0)e.push([a,b]);
    const s=rand(n);assert.deepEqual(solve(n,e,s),brute(n,e,s));
  }
  const chain=Array.from({length:99999},(_,i)=>[i,i+1]);
  const out=solve(100000,chain,0);assert.deepEqual(out.length,100000);assert.deepEqual(out[99999],[99999,1]);
  const layers=60,e=[[0,1],[0,2]];
  for(let l=1;l<layers;l++)for(let a=2*l-1;a<=2*l;a++)for(let b=2*l+1;b<=2*l+2;b++)e.push([a,b]);
  const routes=solve(2*layers+1,e,0);
  assert.deepEqual(routes[2*layers],[layers,Number((2n**BigInt(layers-1))%1000000007n)]);
  return {fixed:fixed.length,random:400,stress:2};
}

console.log("PASS hard", hardTests(solve, assert));
