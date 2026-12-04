"use strict";
const assert = require("node:assert/strict");
const { backupDepotDistances: solve } = require("./solution");

function hardTests(solve,assert) {
  const fixed=[
    [1,[],[],[null]], [1,[],[0],[null]],
    [4,[[0,1,1],[1,2,1],[2,3,1]],[0,3],[3,2,2,3]],
    [3,[[0,1,0],[1,2,0]],[0,2],[0,0,0]],
    [4,[[0,1,2],[2,3,2]],[0,1],[2,2,null,null]],
    [3,[[0,1,10],[0,1,2],[1,2,3],[1,1,0]],[0,2],[5,3,5]],
    [4,[[0,3,1],[1,3,1],[2,3,1]],[0,1,2],[2,2,2,1]],
    [2,[[0,1,1000000000]],[0,1],[1000000000,1000000000]],
    [3,[[0,1,1000000000],[1,2,1000000000]],[0,2],[2000000000,1000000000,2000000000]]
  ];
  for(const [n,e,d,a] of fixed) assert.deepEqual(solve(n,e,d),a);
  // Independent oracle: Floyd-Warshall, then sort one distance per depot.
  function oracle(n,roads,depots){
    const dist=Array.from({length:n},(_,u)=>Array.from({length:n},(_,v)=>u===v?0:Infinity));
    for(const [u,v,w] of roads) dist[u][v]=dist[v][u]=Math.min(dist[u][v],w);
    for(let k=0;k<n;k++) for(let i=0;i<n;i++) for(let j=0;j<n;j++)
      dist[i][j]=Math.min(dist[i][j],dist[i][k]+dist[k][j]);
    return dist.map(row=>{
      const ds=depots.map(d=>row[d]).filter(Number.isFinite).sort((a,b)=>a-b);
      return ds.length<2?null:ds[1];
    });
  }
  let seed=88412;
  function rand(k){seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;return (seed>>>0)%k;}
  for(let t=0;t<1800;t++){
    const n=1+rand(10),roads=Array.from({length:rand(40)},()=>[rand(n),rand(n),rand(10)]);
    const depots=Array.from({length:n},(_,i)=>i).filter(()=>rand(3)===0);
    assert.deepEqual(solve(n,roads,depots),oracle(n,roads,depots));
  }
  const n=100000, edges=Array.from({length:n-1},(_,i)=>[i,i+1,1000000000]);
  assert.deepEqual(solve(n,edges,[0,n-1]),Array.from({length:n},(_,i)=>Math.max(i,n-1-i)*1000000000));
  const star=Array.from({length:n-1},(_,i)=>[0,i+1,0]);
  assert.deepEqual(solve(n,star,Array.from({length:n},(_,i)=>i)),Array(n).fill(0));
  return {fixed:fixed.length,random:1800,stress:2};
}

console.log("PASS hard", hardTests(solve, assert));
