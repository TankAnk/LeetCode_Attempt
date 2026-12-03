/*
- There is a new alien language that uses the English alphabet. However, the order of its letters is unknown to you.
- You are given a list of strings words from the dictionary of this alien language.
- It is claimed that the strings in words are sorted lexicographically according to the rules of this language.
- If this claim is incorrect, and the given ordering of words cannot correspond to any valid ordering of letters, return an empty string "".
- Otherwise, return a string containing all the unique letters in the alien language, sorted in lexicographically increasing order according to its rules.
- If multiple valid orderings exist, return any of them.

Example 1:
Input: words = ["wrt","wrf","er","ett","rftt"]
Output: "wertf"

Example 2:
Input: words = ["z","x"]
Output: "zx"

Example 3:
Input: words = ["z","x","z"]
Output: ""
Explanation: The ordering is invalid, so return an empty string.

Constraints:
- 1 <= words.length <= 100
- 1 <= words[i].length <= 100
- words[i] consists of only lowercase English letters.

In simple words:
- Assumption:
  + All element from words are lexicographically sort.
  + Those, we can decipher the alphabet order.
- Task: Determine that alphabet's character order.
- Validation: If no possible alphabet can explain the given ordering, return ""

Compare 2 strings lexicographically:
- Compare their characters from left to right.
- At the first position where the characters differ:
  + The string whose character comes earlier in the alphabet is considered smaller.
  + If all characters in the shorter string match the corresponding characters in the longer string, the shorter string is considered smaller.
- If both strings have the same length and all characters match, they are equal.

["wrt", "wrf", "er", "ett", "rftt"]
"wrt" vs "wrf": t < f
"wrf" vs "er": w < e
"er" vs "ett": r < t < f
"ett" vs "rftt": w < e < r < t < f
--> w < e < r < t < f

["z","x","z"]
"z" vs "x": z < x
"x" vs "z": x < z
--> Invalid

["abc","ab"]
"abc" vs "ab": c < '\0'
--> Invalid
*/

#define MAX_WORDS_SIZE 100

/*
- Custom string compare function.
- Return:
  + 0 if they are equal.
  + 1 if they are different (and return smaller char to c1 and larger char to c2).
  + -1 if the left string has smaller length.
  + -2 iif the left string has larger length.
*/
int str_cmp(char *s1, char *s2, char *c1, char *c2)
{
  int i = 0, j = 0;
  while (s1[i] != '\0' && s2[j] != '\0')
  {
    if (s1[i] != s2[j])
    {
      *c1 = s1[i];
      *c2 = s2[j];
      return 1;
    }

    i++;
    j++;
  }

  // 2 string are equal.
  if (s1[i] == s2[j])
    return 0;

  // s1 has smaller length.
  if (s2[j] != '\0')
    return -1;

  // s1 has longer length.
  return -2;
}

char *alienOrder(char **words, int wordsSize)
{
  // 1. Build all the edges and record all characters seen.
  // Record characters seen.
  bool seen[26] = {0};
  for (int i = 0; i < wordsSize; i++)
    for (int j = 0; words[i][j] != '\0'; j++)
      seen[words[i][j] - 'a'] = true;

  // Build the edges.
  // Maximum 100 words -> Maximum 99 pairs + 1 because I'm insecured and 100 looks better.
  char edges[MAX_WORDS_SIZE][2];
  int edges_size = 0;
  bool graph[26][26] = {0}; // graph[i][j] = Is there a directed edge from i to j?
  for (int i = 1; i < wordsSize; i++)
  {
    char c1;
    char c2;
    int cmp_res = str_cmp(words[i - 1], words[i], &c1, &c2);

    // If the left length > the right word length, the words are invalid.
    if (cmp_res == -2)
      return "";

    /*
      - If the left word length < the right word length but all char from the left word
      matched the right word, no information gained.
      - If both word are equal, no information gained either.
    */
    if (cmp_res == -1 || cmp_res == 0)
      continue;

    // Avoid duplication.
    if (!graph[c1 - 'a'][c2 - 'a'])
    {
      edges[edges_size][0] = c1;
      edges[edges_size++][1] = c2;
      graph[c1 - 'a'][c2 - 'a'] = true;
    }
  }

  //2. Calculate indegree.
  // Indegree: the number of DIRECTED edges that point INTO a vertex in a DIRECTED GRAPH.
  int indegree[26] = {0};
  for (int i = 0; i < 26; i++)
    for (int j = 0; j < 26; j++)
      if (graph[i][j])
        indegree[j]++;

  /*
    3. Kahn's Algorithm: A vertex with indegree 0 has no prerequisites, so it can safely be placed next in the ordering.
    - Find vertices with indegree 0.
    - Select one and add it to the result.
    - Remove its outgoing edges.
    - Decrease the indegree of its neighbors.
    - Repeat until no more vertices can be processed.
  */

  char *result = malloc(27 * sizeof(*result));
  memset(result, '\0', 27 * sizeof(*result));
  int size = 0;

  // Enqueue initial vertices with indegree 0.
  int queue[26];
  int front = 0, rear = 0;
  for (int i = 0; i < 26; i++)
    if (seen[i] && indegree[i] == 0)
      queue[rear++] = i;

  while (front != rear)
  {
    // Add it to the result.
    int i = queue[front++];
    result[size++] = i + 'a';
    for (int j = 0; j < 26; j++)
    {
      if (graph[i][j])
      {
        indegree[j]--;
        graph[i][j] = false;

        if (indegree[j] == 0)
          queue[rear++] = j;
      }
    }
  }

  // Check if the the total processed character matched the total seen characters.
  int cnt = 0;
  for (int i = 0; i < 26; i++)
    if (seen[i])
      cnt++;

  if (size != cnt)
  {
    free(result);
    return "";
  }

  return result;
}
