"use strict";

function shortestRouteCounts(n,edges,source){
  const mod=1000000007;
  const adj=Array.from({length:n},()=>[]);
  for(const [u,v] of edges) adj[u].push(v);
  const dist=Array(n).fill(-1), ways=Array(n).fill(0);
  const queue=[source]; dist[source]=0;ways[source]=1;
  for(let head=0;head<queue.length;head++){
    const u=queue[head];
    for(const v of adj[u]){
      if(dist[v]===-1){dist[v]=dist[u]+1;queue.push(v);}
      if(dist[v]===dist[u]+1) ways[v]=(ways[v]+ways[u])%mod;
    }
  }
  return dist.map((d,i)=>[d,ways[i]]);
}

module.exports = { shortestRouteCounts };
