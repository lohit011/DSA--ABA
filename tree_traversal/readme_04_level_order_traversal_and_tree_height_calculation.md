# 04. Level-Order Traversal and Tree Height Calculation

## Problem Statement
Perform breadth-first (level-order) traversal of a binary tree using a queue and compute the height of the tree recursively (in terms of edges).

## Algorithm
1. **Height (`height(root)`):**
   - If `root == NULL`, return `-1`.
   - Recursively compute `lh = height(root->left)` and `rh = height(root->right)`.
   - Return `1 + max(lh, rh)`.
2. **Level-Order Traversal:**
   - If `root == NULL`, print empty message and return.
   - Enqueue `root` into an array queue.
   - While `front < rear`: dequeue `curr`, print `curr->data`, and enqueue non-null `curr->left` and `curr->right`.

## Source Code (`04_level_order_height.c`)
- Repository file: https://github.com/lohit011/DSA--ABA/blob/main/04_level_order_height.c

## Sample Input & Output
- **Input:** Binary tree with nodes `1, 2, 3, 4, 5, 6` (`6` as left child of `4`).
- **Output:**
```text
Level-Order Traversal: 1 2 3 4 5 6
Tree Height (edges): 3
```

## Test Cases
| Test Case | Expected Output |
|---|---|
| 6-node tree (`1..6`) | Level-Order: `1 2 3 4 5 6`, Height: `3` |
| Empty tree (`NULL`) | `Tree is empty.`, Height: `-1` |
| Single root node | Level-Order: `<root>`, Height: `0` |

## Time and Space Complexity Analysis
- **Time Complexity:** `O(n)` for both level-order traversal and height calculation.
- **Space Complexity:** `O(w)` for the queue (up to `O(n)`) and `O(h)` recursion stack for height.