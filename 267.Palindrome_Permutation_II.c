/*
- Given a string s, return all unique palindromic permutations of the string.
- You may return the permutations in any order.
- If no palindromic permutation can be formed from s, return an empty list.

Example 1:
Input: s = "aabb"
Output: ["abba", "baab"]

Example 2:
Input: s = "abc"
Output: []

Constraints:
- 1 <= s.length <= 16
- s consists of only lowercase English letters.
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

bool canPermutePalindrome(char *s, int len, int *frequency, char *odd_letter)
{
  for (int i = 0; i < len; i++)
    frequency[s[i] - 'a']++;

  int odd_cap = (len % 2 == 0) ? 0 : 1;
  int odd_cnt = 0;

  for (int i = 0; i < 26; i++)
  {
    if ((frequency[i] & 1) == 1)
    {
      odd_cnt++;

      if (odd_cnt > odd_cap)
        return false;

      *odd_letter = i + 'a';
    }
  }

  return true;
}

/*
Length 6, a: 2, b: 2, c: 2
a appears 2 times -> axxxxa, xaxxax, xxaaxx
b appears 2 times -> bxxxxb, xbxxbx, xxbbxx
c appears 2 times -> cxxxxc, xcxxcx, xxccxx

Length 7, a: 3, b: 2, c: 2
a appears 3 times -> xxaaaxx, xaxaxax, axxaxxa -> Force the letter that has odd frequency to be in the middle
b appears 2 times -> bxxxxb, xbxxbx, xxbbxx
c appears 2 times -> cxxxxc, xcxxcx, xxccxx

Avoid duplicated string by enforcing a starting index for tmp_buf
*/
void solve(int *frequency, char ***result, int *returnSize, int *capacity, char *tmp_buf, int buf_start, int buf_size, int len, char odd_letter)
{
  if (odd_letter != 0)
  {
    buf_size += 1;
    tmp_buf[len / 2] = odd_letter;
    frequency[odd_letter - 'a']--;

    solve(frequency, result, returnSize, capacity, tmp_buf, buf_start, buf_size, len, 0);

    return;
  }

  if (buf_size >= len)
  {
    if (*returnSize == *capacity)
    {
      *capacity *= 2;
      *result = realloc(*result, *capacity * sizeof(**result));
    }

    (*result)[*returnSize] = malloc((len + 1) * sizeof(***result));
    memcpy((*result)[*returnSize], tmp_buf, len * sizeof(***result));
    (*result)[*returnSize][len] = '\0';
    (*returnSize)++;

    return;
  }

  for (int i = 0; i < 26; i++)
  {
    if (frequency[i] == 0)
      continue;

    char letter = i + 'a';
    for (int j = buf_start; j < len / 2; j++)
    {
      if (tmp_buf[j] != 0)
        continue;

      tmp_buf[j] = letter;
      tmp_buf[len - 1 - j] = letter;
      buf_size += 2;
      frequency[i] -= 2;

      solve(frequency, result, returnSize, capacity, tmp_buf, j + 1, buf_size, len, odd_letter);

      tmp_buf[j] = 0;
      tmp_buf[len - 1 - j] = 0;
      buf_size -= 2;
      frequency[i] += 2;
    }
  }
}

char **generatePalindromes(char *s, int *returnSize)
{
  *returnSize = 0;
  int len = strlen(s);
  int frequency[26] = {0};
  char odd_letter = 0;
  if (!canPermutePalindrome(s, len, frequency, &odd_letter))
    return NULL;

  char tmp_buf[len];
  memset(tmp_buf, 0, len * sizeof(*tmp_buf));
  int capacity = 32;
  char **result = malloc(capacity * sizeof(*result));

  solve(frequency, &result, returnSize, &capacity, tmp_buf, 0, 0, len, odd_letter);

  return result;
}

int main(void)
{
    struct TestCase {
        char s[16];
        const char** expected;
        int expectedSize;
    };

    const char* expected1[] = {"abba", "baab"};
    const char* expected2[] = {"abcba", "bacab"};
    const char* expected3[] = {"baaaaab", "abaaaba", "aababaa"};

    struct TestCase tests[] = {
        {"aabb", expected1, 2},
        {"aabbc", expected2, 2},
        {"aaaaabb", expected3, 3}
    };

    int numTests = sizeof(tests) / sizeof(tests[0]);
    int passed = 0;

    for (int t = 0; t < numTests; t++)
    {
        int returnSize = 0;
        char** result = generatePalindromes(tests[t].s, &returnSize);

        printf("Test %d:\n", t + 1);
        printf("Input: \"%s\"\n", tests[t].s);
        printf("Output: [");

        for (int i = 0; i < returnSize; i++)
        {
            printf("\"%s\"%s", result[i],
                   (i == returnSize - 1) ? "" : ", ");
        }

        printf("]\n");

        bool testPassed = returnSize == tests[t].expectedSize;

        for (int i = 0; i < tests[t].expectedSize; i++)
        {
            bool found = false;

            for (int j = 0; j < returnSize; j++)
            {
                if (strcmp(result[j], tests[t].expected[i]) == 0)
                {
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                testPassed = false;
                break;
            }
        }

        if (testPassed)
            passed++;

        printf("Result: %s\n\n", testPassed ? "PASS" : "FAIL");

        for (int i = 0; i < returnSize; i++)
            free(result[i]);

        free(result);
    }

    printf("%d/%d tests passed.\n", passed, numTests);

    return passed == numTests ? 0 : 1;
}
