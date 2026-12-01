/*
- There are a row of n houses, each house can be painted with one of the k colors.
- The cost of painting each house with a certain color is different.
- You have to paint all the houses such that no two adjacent houses have the same color.
- The cost of painting each house with a certain color is represented by a n x k cost matrix. For example, costs[0][0] is the cost of painting house 0 with color 0; costs[1][2] is the cost of painting house 1 with color 2, and so on...
- Find the minimum cost to paint all houses.

Example 1:
Input: costs = [[1,5,3],[2,9,4]]
Output: 5
Explanation:
Paint house 0 into color 0, paint house 1 into color 2.
Minimum cost: 1 + 4 = 5;

Or paint house 0 into color 2, paint house 1 into color 0.
Minimum cost: 3 + 2 = 5.

Constraints:
- costs.length == n
- costs[i].length == k
- 1 <= n <= 100
- 2 <= k <= 20
- 1 <= costs[i][j] <= 20
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum 100 houses * maximum 20/house + 1
#define CAP_VAL 2001
#define N 100
#define K 20

/** Top-down 2D
int solve(int **costs, int house_count, int color_count, int curr_house, int prev_color, int **memo)
{
  if (curr_house >= house_count)
    return 0;

  if (memo[curr_house][prev_color] != -1)
    return memo[curr_house][prev_color];

  int final_cost = CAP_VAL;
  for (int i = 0; i < color_count; i++)
  {
    if (i == prev_color)
      continue;

    int curr_cost = costs[curr_house][i] + solve(costs, house_count, color_count, curr_house + 1, i, memo);
    final_cost = (final_cost <= curr_cost) ? final_cost : curr_cost;
  }

  memo[curr_house][prev_color] = final_cost;
  return memo[curr_house][prev_color];
}

int minCostII(int **costs, int costsSize, int *costsColSize)
{
  // memo[i][j] = memo[current house][previous house color].
  int **memo = malloc(costsSize * sizeof(*memo));
  for (int i = 0; i < costsSize; i++)
  {
    if (i == 0)
    {
      memo[i] = malloc((costsColSize[0] + 1) * sizeof(**memo));
      memset(memo[i], -1, (costsColSize[0] + 1) * sizeof(**memo));
    }

    else
    {
      memo[i] = malloc(costsColSize[0] * sizeof(**memo));
      memset(memo[i], -1, costsColSize[0] * sizeof(**memo));
    }
  }

  int result = solve(costs, costsSize, costsColSize[0], 0, costsColSize[0], memo);

  for (int i = 0; i < costsSize; i++)
    free(memo[i]);
  free(memo);

  return result;
}
*/

/* Bottom-up 2D
2 houses and 3 colors:
House 0: [1, 5, 3]
House 1: [2, 9, 4]

memo:
House 0: [?, ?, ?, ?]
House 1: [?, ?, ?, ?]
House 2: [0, 0, 0, 0]

memo[1][0]: The previous house is painted color 0 -> min(9, 4) = 4
House 0: [?, ?, ?, ?]
House 1: [4, ?, ?, ?]
House 2: [0, 0, 0, 0]

memo[1][1]: The previous house is painted color 1 -> min(2, 4) = 2
House 0: [?, ?, ?, ?]
House 1: [4, 2, ?, ?]
House 2: [0, 0, 0, 0]

memo[1][2]: The previous house is painted color 2 -> min(4, 2) = 2
House 0: [?, ?, ?, ?]
House 1: [4, 2, 2, 2]
House 2: [0, 0, 0, 0]

memo[1][3]: The previous house is unknown -> min(2, 9, 4) = 2
House 0: [?, ?, ?, ?]
House 1: [4, 2, 2, 2]
House 2: [0, 0, 0, 0]

memo[0][0]: The previous house painted color 0, can only paint color 1 (cost 5) or color 2 (cost 3).
- If paint house 0 w/ color 1:
  + The color of the house BEFORE HOUSE 1 is 1.
  + The min cost to paint HOUSE 1 if the previous house color is 1 is memo[1][1].
  -> Paint house 0 w/ color 1 + Min cost of paint house 1 w/ previous color 1
  -> costs[0][1] + memo[1][1] = 5 + 2 = 7

- If paint house 0 w/ color 2:
  + The color of the house BEFORE HOUSE 1 is 2.
  + The min cost to paint HOUSE 1 if the previous house color is 2 is memo[1][2].
  -> Paint house 0 w/ color 2 + Min cost of paint house 1 w/ previous color 2
  -> costs[0][2] + memo[1][2] = 3 + 2 = 5
--> memo[0][0] = Min (7, 5) = 5

House 0: [5, ?, ?, ?]
House 1: [4, 2, 2, 2]
House 2: [0, 0, 0, 0]

Apply the same logic:
House 0: [5, 5, 5, 5]
House 1: [4, 2, 2, 2]
House 2: [0, 0, 0, 0]
*/
int minCostII(int **costs, int costsSize, int *costsColSize)
{
  // memo[i][j] = The min cost of painting house i if the PREVIOUS HOUSE is painted in color j.
  // i = costsSize: The hous after the last house (all cost = 0).
  // j = costsColSize[0]: The previous house color is unknown / there is no previous house.
  int memo[costsSize + 1][costsColSize[0] + 1];
  memset(memo[costsSize], 0, (costsColSize[0] + 1) * sizeof(**memo));

  // Start from the last house.
  for (int house = costsSize - 1; house >= 0; house--)
  {
    // Choose the color for the PREVIOUS house (including sentinel).
    for (int prev_color = 0; prev_color <= costsColSize[0]; prev_color++)
    {
      int min_val = CAP_VAL;

      // Choose the color for the CURRENT house (NOT including sentinel).
      for (int curr_color = 0; curr_color < costsColSize[0]; curr_color++)
      {
        if (curr_color == prev_color)
          continue;

        int curr_cost = costs[house][curr_color] + memo[house + 1][curr_color];
        min_val = (min_val <= curr_cost) ? min_val : curr_cost;
      }

      memo[house][prev_color] = min_val;
    }
  }

  return memo[0][costsColSize[0]];
}

void runTest(int** costs, int n, int* costsColSize, int expected) {
  int result = minCostII(costs, n, costsColSize);

  printf("Expected: %d | Actual: %d | %s\n",
         expected,
         result,
         result == expected ? "PASS" : "FAIL");
}

int main(void) {
  // Test case 1
  int data1[][3] = {
    {1, 5, 3},
    {2, 9, 4}
  };

  int* costs1[] = {data1[0], data1[1]};
  int cols1[] = {3, 3};

  runTest(costs1, 2, cols1, 5);

  // Test case 2
  int data2[][2] = {
    {1, 3},
    {2, 4}
  };

  int* costs2[] = {data2[0], data2[1]};
  int cols2[] = {2, 2};

  runTest(costs2, 2, cols2, 5);

  // Test case 3
  int data3[][3] = {
    {17, 2, 17},
    {16, 16, 5},
    {14, 3, 19}
  };

  int* costs3[] = {data3[0], data3[1], data3[2]};
  int cols3[] = {3, 3, 3};

  runTest(costs3, 3, cols3, 10);

  int data4[N][K];
  int* costs4[N];
  int cols4[N];

  for (int i = 0; i < N; i++) {
    costs4[i] = data4[i];
    cols4[i] = K;

    for (int j = 0; j < K; j++) {
      data4[i][j] = 20;
    }
  }

  runTest(costs4, N, cols4, 2000);

  return 0;
}
