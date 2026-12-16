# DSA--ABA
# BCSPCC313 - Data Structures and Applications

Lohit Hiremath  
BIET26CS607  
3rd Sem, C Section  
BIET Davangere  
Guide: proff Sushma S G  

## About this work

This repo has 14 C programs we wrote for our 3rd sem Data Structures activity assignment at BIET Davangere. We picked two programs per topic across seven topics from the syllabus and tested them with sample inputs.

Repo link: https://github.com/<your-username>/BCSPCC313-DSA-Activity

## Programs

1. Stacks and queues: `01_infix_to_postfic.c`, `02_circular_queue.c`
2. Trees: `03_tree_traversals.c`, `04_level_order_height.c`
3. Threaded binary trees: `05_right_threaded_tree.c`, `06_threaded_bst_search.c`
4. Binary search trees: `07_bst_operations.c`, `08_bst_min_max_kth.c`
5. Graphs: `09_graph_bfs.c`, `10_graph_dfs_components.c`
6. Hashing: `11_hash_linear_probing.c`, `12_hash_separate_chaining.c`
7. Leftist trees: `13_leftist_tree_meld_insert.c`, `14_leftist_tree_delete_min.c`

## Notes from building them

- Infix to postfix and circular queue were straightforward once stack boundaries and wrap-around (`%`) indices were handled cleanly.
- Tree traversals and height helped clear up how recursion moves down left and right branches; level order needed a basic queue.
- Right-threaded trees saved stack space during inorder traversal, though keeping track of `rthread` vs actual child pointers took care during insert and search.
- For BST deletion, handling two children using the inorder successor kept the tree valid, and inorder gave the k-th smallest value directly.
- Adjacency matrix with a `visited` array worked fine for small test graphs in BFS, DFS, and finding disconnected components.
- Linear probing ran into clustering as slots filled up, whereas separate chaining kept collisions inside linked lists per bucket.
- Leftist trees relied on `npl` and melding along the right path so merge and delete-min stay logarithmic.

## Takeaway

Writing these out in C and checking edge cases made the structures much clearer than just reading notes for class or lab prep.
