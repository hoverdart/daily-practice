"use strict";

function longestDedupWindow(events, penalties, budget) {
  const counts = new Map();
  let left=0, excess=0, bestStart=0, bestLength=0;
  for (let right=0; right<events.length; right++) {
    const id=events[right], old=counts.get(id) ?? 0;
    if (old>0) excess+=penalties.get(id);
    counts.set(id,old+1);
    while (excess>budget) {
      const first=events[left++], f=counts.get(first);
      if (f>1) {
        excess-=penalties.get(first);
        counts.set(first,f-1);
      } else counts.delete(first);
    }
    const length=right-left+1;
    if (length>bestLength) {
      bestLength=length;
      bestStart=left;
    }
  }
  return [bestStart,bestStart+bestLength];
}

module.exports = { longestDedupWindow };
