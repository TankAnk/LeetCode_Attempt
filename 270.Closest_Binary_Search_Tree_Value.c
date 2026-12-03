/*
- Given the root of a non-empty Binary Search Tree (BST) and a target value, find and return the value in the BST that is closest to the target.
- The target value is a floating-point number.
- You are guaranteed that there is exactly one unique value in the BST that is closest to the target.

Example 1:
Input: root = [4,2,5,1,3], target = 3.714286
Output: 4

Example 2:
Input: root = [1], target = 4.428571
Output: 1:

Constraints:
- The number of nodes in the tree is in the range [1, 10^4].
- 0 <= Node.val <= 10^9
- (-10)^9 <= target <= 10^9
*/
#include <stdio.h>
#include <stdlib.h>

// 10^9 - (-10^9) + 1
#define CAP_DIFF_VAL 2000000001.0

struct TreeNode {
  int val;
  struct TreeNode *left;
  struct TreeNode *right;
};

typedef struct TreeNode Node;

void traverse(Node *root, double target, double *min_diff, int *result)
{
  if (!root || *min_diff == 0)
    return;

  double d_val = (double)root->val;
  double diff = (d_val > target) ? d_val - target : target - d_val;
  if (diff < *min_diff)
  {
    *min_diff = diff;
    *result = root->val;

    if (*min_diff == 0)
      return;
  }

  if (target > d_val)
    traverse(root->right, target, min_diff, result);
  else
    traverse(root->left, target, min_diff, result);
}

int closestValue(Node *root, double target)
{
  double min_diff = CAP_DIFF_VAL;
  int result = root->val;

  traverse(root, target, &min_diff, &result);
  return result;
}

/* Create a new tree node */
struct TreeNode* createNode(int val) {
    struct TreeNode* node = malloc(sizeof(struct TreeNode));

    if (node == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    node->val = val;
    node->left = NULL;
    node->right = NULL;

    return node;
}

/* Free the allocated tree */
void freeTree(struct TreeNode* root) {
    if (root == NULL) {
        return;
    }

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

/* Run a test case */
void runTest(int testNumber, struct TreeNode* root, double target, int expected)
{
  int actual = closestValue(root, target);

  printf(
    "Test %d: %s | Expected: %d | Actual: %d\n",
    testNumber,
    actual == expected ? "PASSED" : "FAILED",
    expected,
    actual
    );

  freeTree(root);
}

int main(void) {

  /*
   * Test 1:
   *       4
   *      / \
   *     2   5
   *    / \
   *   1   3
   *
   * Target: 3.714286
   * Expected: 4
   */
  struct TreeNode* root1 = createNode(4);
  root1->left = createNode(2);
  root1->right = createNode(5);
  root1->left->left = createNode(1);
  root1->left->right = createNode(3);

  runTest(1, root1, 3.714286, 4);


  /*
   * Test 2:
   *     1
   *
   * Target: 4.428571
   * Expected: 1
   */
  struct TreeNode* root2 = createNode(1);

  runTest(2, root2, 4.428571, 1);

  /*
   * Test 3:
   *       8
   *      / \
   *     3   10
   *
   * Target: 5.0
   * Expected: 3
   */
  struct TreeNode* root4 = createNode(8);
  root4->left = createNode(3);
  root4->right = createNode(10);

  runTest(3, root4, 5.0, 3);


  return 0;
}
