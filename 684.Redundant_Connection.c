/*
1. Unrooted tree in graph theory is an undirected graph that:
- Is connected AND
- Contains no cycles.
There is no designated root. Any vertex can serve as a starting point if you want to traverse the graph.
--> This problem refers to this kind of tree.

2. Rooted tree in data structures
- Has exactly 1 designated root.
- Its vertices can be organized into:
  + Parent-child relationships.
  + Levels or depths.
  + Subtrees.
Every rooted tree can be represented as an unrooted tree, but an unrooted tree doesn't inherently specify a root.

Approach:
- Use Union-Find or Disjoint Set Union (DSU)
- The edge that we detect the cycle is the answer because:
  + The original graph is a tree.
  + Exactly ONE edge is added.
  Therefore, exactly ONE cycle exists.

Ex:
[3,7],[1,4],[2,8],[1,6],[7,9],[6,10],[1,7],[2,3],[8,9],[5,9]
Initially:
idx = [0 1 2 3 4 5 6 7 8 9 10]
val = [0 1 2 3 4 5 6 7 8 9 10]

[3,7]: val[3] = 3, val[7] = 7 -> val[3] = 7
idx = [0 1 2 3 4 5 6 7 8 9 10]
val = [0 1 2 7 4 5 6 7 8 9 10]

[1,4]: val[1] = 1, val[4] = 4 -> val[1] = 4
idx = [0 1 2 3 4 5 6 7 8 9 10]
val = [0 4 2 7 4 5 6 7 8 9 10]

[2,8]: val[2] = 2, val[8] = 8 -> val[2] = 8
idx = [0 1 2 3 4 5 6 7 8 9 10]
val = [0 4 8 7 4 5 6 7 8 9 10]

[1,6]: val[1] = val[4] = 4, val[6] = 6 -> val[4] = 6
idx = [0 1 2 3 4 5 6 7 8 9 10]
val = [0 4 8 7 6 5 6 7 8 9 10]

[7,9]: val[7] = 7, val[9] = 9 -> val[7] = 9
idx = [0 1 2 3 4 5 6 7 8 9 10]
val = [0 4 8 7 6 5 6 9 8 9 10]

[6,10]: val[6] = 6, val[10] = 10 -> val[6] = 10
idx = [0 1 2 3 4 5 6  7 8 9 10]
val = [0 4 8 7 6 5 10 9 8 9 10]

[1,7]: val[1] = val[4] = val[6] = val[10] = 10, val[7] = val[9] = 9
-> val[10] = 9
idx = [0 1 2 3 4 5 6  7 8 9 10]
val = [0 4 8 7 6 5 10 9 8 9 9]

[2,3]: val[2] = val[8] = 8, val[3] = val[7] = val[9] = 9
-> val[8] = 9;
idx = [0 1 2 3 4 5 6  7 8 9 10]
val = [0 4 8 7 6 5 10 9 9 9 9]

[8,9]: val[8] = val[9] = 9, val[9] = 9 -> cycle detected
*/
int find_represent(int *represents, int i)
{
  if (represents[i] != i)
    represents[i] = find_represent(represents, represents[i]);

  return represents[i];
}

int *findRedundantConnection(int **edges, int edgesSize, int *edgesColSize, int *returnSize)
{
  *returnSize = 0;
  int *result = NULL;

  // Off by 1 because they use 1 to n instead of 0 to n - 1 wth.
  int represents[edgesSize];
  for (int i = 0; i < edgesSize; i++)
    represents[i] = i;

  for (int i = 0; i < edgesSize && !result; i++)
  {
    // Off by 1.
    int re1 = find_represent(represents, edges[i][0] - 1);
    int re2 = find_represent(represents, edges[i][1] - 1);

    // Cycle detected.
    if (re1 == re2)
    {
      *returnSize = 2;
      result = malloc(*returnSize * sizeof(*result));
      memcpy(result, edges[i], 2 * sizeof(*result));
    }

    else
      represents[re1] = re2;
  }

  return result;
}
