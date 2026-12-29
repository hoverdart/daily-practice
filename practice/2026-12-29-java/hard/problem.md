# Escalation Routes with Credits — Hard / Optional

A support organization models escalation routes between n teams as a directed acyclic graph. Traversing an escalation edge adds its signed cost; a negative cost is a credit for completing a specialist handoff. The graph is guaranteed acyclic, but team IDs are not necessarily in dependency order. From one source team, find the minimum total cost to every team.

Implement `public static long[] escalationCosts(int n, int[][] edges, int source)`. Teams are numbered 0 through n-1. Each edge is [from,to,cost]. Parallel edges are allowed; edges may be in any order. Return an array of length n; unreachable teams get Long.MAX_VALUE, and source gets 0. Do not mutate edges. 1 ≤ n ≤ 100,000; 0 ≤ edges.length ≤ 200,000; costs in [-10^9,10^9]. Aim for O(n+edges.length) time. Standard Java collections permitted.

Example: n=5, edges=[[0,1,2],[0,2,7],[2,1,-9],[1,3,4]], source=0. Return [0,-2,7,2,Long.MAX_VALUE]. The route through team 2 improves the cost to team 1 despite its higher initial cost.

Run `javac Solution.java TestSolution.java && java TestSolution` in this folder. Make a genuine attempt before opening reference/.
