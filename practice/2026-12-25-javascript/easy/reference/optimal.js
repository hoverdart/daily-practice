"use strict";

function cancelSignals(ids){
  const stack=[];
  for(const x of ids){
    if(stack.length && stack[stack.length-1]===x) stack.pop();
    else stack.push(x);
  }
  return stack;
}

module.exports = { cancelSignals };
