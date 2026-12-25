"use strict";

function alternatingDispatch(n,edges,source){
  const adj=Array.from({length:n},()=>[]);
  for(const [u,v,c] of edges)adj[u].push([v,c]);
  const dist=new Int32Array(2*n).fill(-1);
  const q=new Int32Array(2*n);
  let head=0,tail=0;
  for(let c=0;c<2;c++){const s=2*source+c;dist[s]=0;q[tail++]=s;}
  while(head<tail){
    const s=q[head++],u=Math.floor(s/2),last=s%2;
    for(const [v,c] of adj[u]){
      if(c===last)continue;
      const next=2*v+c;
      if(dist[next]!==-1)continue;
      dist[next]=dist[s]+1;q[tail++]=next;
    }
  }
  return Array.from({length:n},(_,v)=>{
    const a=dist[2*v],b=dist[2*v+1];
    return a<0?b:b<0?a:Math.min(a,b);
  });
}

module.exports = { alternatingDispatch };
