"use strict";

function prefixLoads(words, queries) {
  const root = {count:0, children:new Map()};
  for (const word of words) {
    let node = root;
    node.count++;
    for (const ch of word) {
      if (!node.children.has(ch)) node.children.set(ch,{count:0,children:new Map()});
      node = node.children.get(ch);
      node.count++;
    }
  }
  return queries.map(prefix => {
    let node = root;
    for (const ch of prefix) {
      node = node.children.get(ch);
      if (node === undefined) return 0;
    }
    return node.count;
  });
}

module.exports = { prefixLoads };
