"use strict";
const assert = require("node:assert/strict");
const { longestDedupWindow: solve } = require("./solution");

function mediumTests(solve,assert) {
  const p=new Map([["a",5],["b",2],["c",8]]);
  const fixed=[
    [[],0,[0,0]], [["a"],0,[0,1]], [["a","a"],4,[0,1]],
    [["a","b","b","a","c"],2,[1,5]],
    [["a","b","a","b"],0,[0,2]],
    [["a","a","a","a"],10,[0,3]],
    [["b","b","c","c"],10,[0,4]],
    [["c","a","c","b","a"],5,[1,5]]
  ];
  for(const [a,b,e] of fixed) assert.deepEqual(solve(a,p,b),e);
  function oracle(a,p,b){
    let best=[0,0];
    for(let l=0;l<a.length;l++){
      for(let r=l+1;r<=a.length;r++){
        const counts=new Map();
        for(let i=l;i<r;i++) counts.set(a[i],(counts.get(a[i])??0)+1);
        let cost=0;
        for(const [id,c] of counts) cost+=(c-1)*p.get(id);
        if(cost<=b && r-l>best[1]-best[0]) best=[l,r];
      }
    }
    return best;
  }
  let seed=71823;
  function rand(k){seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;return (seed>>>0)%k;}
  const ids=["a","b","__proto__","constructor",""];
  for(let t=0;t<1600;t++){
    const p=new Map(ids.map(id=>[id,1+rand(15)]));
    const a=Array.from({length:rand(19)},()=>ids[rand(ids.length)]), b=rand(40);
    assert.deepEqual(solve(a,p,b),oracle(a,p,b));
  }
  assert.deepEqual(solve(Array(200000).fill("a"),new Map([["a",1000000000]]),199999000000000),[0,200000]);
  const a=Array.from({length:200000},(_,i)=>String(i));
  assert.deepEqual(solve(a,new Map(a.map(x=>[x,1])),0),[0,200000]);
  assert.deepEqual(solve(Array(200000).fill("a"),p,0),[0,1]);
  return {fixed:fixed.length,random:1600,stress:3};
}

console.log("PASS medium", mediumTests(solve, assert));
