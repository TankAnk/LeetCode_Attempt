/*
- Given a string s, determine whether any permutation of the string can form a palindrome.
- A palindrome is a string that reads the same forward and backward.
Examples:
s = "code" -> false
s = "aab" -> true
s = "carerac" -> true

Constraints:
- 1 <= s.length <= 5000
- s consists of lowercase English letters.
*/

/*
  - Length 7:
  aaaabbb -> a: 4, b: 3 -> true
  abbbccc -> a: 1, b: 3, c:3 -> false
  aaaaaaa -> a: 7 -> true
  aabbccd -> a: 2, b: 2, c: 2, d: 1 -> true

  - Length 8:
  aaaabbbb -> a: 4, b: 4 -> true
  aaaabbcc -> a: 4, b: 2, c: 2 -> true
  aaabbbcc -> a: 3, b: 3, c: 2 -> false
  abbbbbcc -> a: 1, b: 5, c: 2 -> false

  For a string s w/ length l to have a palindrome permutation:
  - If l is even, no letter should appear odd times.
  - If l is odd, only 1 distinct letter can appear odd times.
*/
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

bool canPermutePalindrome(char *s)
{
  int frequency[26] = {0};
  int len = strlen(s);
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
    }
  }

  return true;
}

int main(void) {
    struct TestCase {
        char s[32];
        bool expected;
    };

    struct TestCase tests[] = {
        {"code", false},
        {"aab", true},
        {"carerac", true},
        {"aaabbb", false},
        {"abbbbb", false},
        {"a", true},
        {"aa", true},
        {"ab", false},
        {"aabb", true},
        {"abc", false},
    };

    int numTests = sizeof(tests) / sizeof(tests[0]);
    int passed = 0;

    for (int i = 0; i < numTests; i++) {
        bool result = canPermutePalindrome(tests[i].s);

        if (result == tests[i].expected) {
            printf("Test %d: PASS\n", i + 1);
            passed++;
        } else {
            printf("Test %d: FAIL | Input: \"%s\" | Expected: %s | Got: %s\n",
                   i + 1,
                   tests[i].s,
                   tests[i].expected ? "true" : "false",
                   result ? "true" : "false");
        }
    }

    printf("\n%d/%d tests passed.\n", passed, numTests);

    return passed == numTests ? 0 : 1;
}
