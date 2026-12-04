"use strict";

function backupDepotDistances(n, roads, depots) {
  const graph=Array.from({length:n},()=>[]);
  for (const [u,v,w] of roads) {
    graph[u].push([v,w]);
    graph[v].push([u,w]);
  }
  // Heap entries are [distance, vertex, depot]. Only distance is the priority.
  const heap=[];
  function push(item) {
    let i=heap.length;
    heap.push(item);
    while (i>0) {
      const p=Math.floor((i-1)/2);
      if (heap[p][0]<=item[0]) break;
      heap[i]=heap[p]; i=p;
    }
    heap[i]=item;
  }
  function pop() {
    const first=heap[0], last=heap.pop();
    if (heap.length) {
      let i=0;
      while (2*i+1<heap.length) {
        let child=2*i+1;
        if (child+1<heap.length && heap[child+1][0]<heap[child][0]) child++;
        if (heap[child][0]>=last[0]) break;
        heap[i]=heap[child]; i=child;
      }
      heap[i]=last;
    }
    return first;
  }
  const firstSource=new Int32Array(n).fill(-1);
  const secondSource=new Int32Array(n).fill(-1);
  const answer=Array(n).fill(null);
  for (const d of depots) push([0,d,d]);
  while (heap.length) {
    const [distance,u,source]=pop();
    if (secondSource[u]!==-1 || firstSource[u]===source) continue;
    if (firstSource[u]===-1) firstSource[u]=source;
    else {
      secondSource[u]=source;
      answer[u]=distance;
    }
    for (const [v,w] of graph[u]) {
      if (secondSource[v]===-1 && firstSource[v]!==source) push([distance+w,v,source]);
    }
  }
  return answer;
}

module.exports = { backupDepotDistances };
