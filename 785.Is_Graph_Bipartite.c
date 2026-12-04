/*
A graph is bipartite if we can partition its vertices into two disjoint sets A and B such that:
- Every vertex belongs to exactly one set.
- No two vertices within the same set are adjacent.
- Every edge connects a vertex in A to a vertex in B.

An undirected graph is bipartite if and only if it does NOT contain an odd cycle.
*/

bool solve(int **graph, int graphSize, int *graphColSize, int *colors, int vertex, int intended_color)
{
  // If this vertex is already painted, check if the color match the intended color.
  if (colors[vertex] != -1)
    return (colors[vertex] == intended_color);

  // Paint the current vertex.
  colors[vertex] = intended_color;

  // Recursively try to paint its neighbours with the opposite color.
  for (int i = 0; i < graphColSize[vertex]; i++)
  {
    int adj = graph[vertex][i];

    // If we cannot paint the neigbour vertex with the opposite color, conflict.
    if (!solve(graph, graphSize, graphColSize, colors, adj, !intended_color))
      return false;
  }

  return true;
}

// Every vertex must have the opposite color from each of its neighbors.
bool isBipartite(int **graph, int graphSize, int *graphColSize)
{
  /*
  0: blue
  1: red
  -1: not painted
  */
  int colors[graphSize];
  memset(colors, -1, graphSize * sizeof(*colors));

  // If this vertex is not painted, I will paint it a color.
  // Can I CONSISTENTLY paint all of its neighbours with the opposite color?
  for (int u = 0; u < graphSize; u++)
    if (colors[u] == -1 && !solve(graph, graphSize, graphColSize, colors, u, 0))
      return false;

  return true;
}
