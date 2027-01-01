"use strict";

function mutualPairs(edges) {
  const seen=new Map();
  let count=0;
  for(const [u,v] of edges){
    if(u===v) continue;
    if(!seen.has(u)) seen.set(u,new Set());
    const out=seen.get(u);
    if(out.has(v)) continue;
    if(seen.get(v)?.has(u)) count++;
    out.add(v);
  }
  return count;
}

module.exports = { mutualPairs };
