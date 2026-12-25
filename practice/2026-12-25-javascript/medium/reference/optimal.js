"use strict";

function shortestAuditSpan(log,required){
  if(required.length===0)return [0,0];
  const need=new Map(), have=new Map();
  for(const x of required)need.set(x,(need.get(x)||0)+1);
  let missing=required.length,left=0,bestL=-1,bestLen=Infinity;
  for(let right=0;right<log.length;right++){
    const x=log[right];
    if(need.has(x)){
      const c=have.get(x)||0;
      if(c<need.get(x))missing--;
      have.set(x,c+1);
    }
    while(missing===0){
      const len=right-left+1;
      if(len<bestLen){bestLen=len;bestL=left;}
      const y=log[left++];
      if(need.has(y)){
        const c=have.get(y)-1;
        have.set(y,c);
        if(c<need.get(y))missing++;
      }
    }
  }
  return bestL<0?[-1,-1]:[bestL,bestL+bestLen];
}

module.exports = { shortestAuditSpan };
