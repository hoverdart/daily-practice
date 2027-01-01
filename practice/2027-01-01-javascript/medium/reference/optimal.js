"use strict";

function longestFeedSpan(topics,costs,budget){
  const active=new Set();
  let left=0,total=0,best=0;
  for(let right=0;right<topics.length;right++){
    const t=topics[right];
    while(active.has(t)||total+costs[right]>budget){
      if(left===right) break;
      active.delete(topics[left]);
      total-=costs[left++];
    }
    if(costs[right]>budget){left=right+1;continue;}
    active.add(t);
    total+=costs[right];
    best=Math.max(best,right-left+1);
  }
  return best;
}

module.exports = { longestFeedSpan };
