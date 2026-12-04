int findCircleNum(int **isConnected, int isConnectedSize, int *isConnectedColSize)
{
  bool visited[isConnectedSize];
  memset(visited, 0, isConnectedSize * sizeof(*visited));
  int result = 0;
  int queue[isConnectedSize];
  int front = 0, rear = 0;

  for (int row = 0; row < isConnectedSize; row++)
  {
    if (visited[row])
      continue;

    /*
    MISTAKE:
    - Did not mark this city as visited
    - The initial thought: "A city is only visited when I fully inspect it (in the 2nd for loop) and discover its adjacent cities".

    CORRECTION:
    - Once the city is already enqueued, it will eventually
    be popped to be inspected in the 2nd for loop.
    - Therefore, we can safely mark it as visited.
    */
    visited[row] = true;
    queue[rear++] = row;

    while (front < rear)
    {
      int curr_row = queue[front++];

      for (int col = 0; col < isConnectedSize; col++)
      {
        if (/*curr_row == col*/ || visited[col] || !isConnected[curr_row][col])
          continue;

        // Same logic for discovered columns.
        visited[col] = true;
        queue[rear++] = col;
      }
    }

    result++;
    front = 0;
    rear = 0;
  }

  return result;
}
