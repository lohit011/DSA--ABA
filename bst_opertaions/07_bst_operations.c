#include <stdio.h>
#include <stdlib.h>

typedef struct BSTNode {
    int data;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

BSTNode* createBSTNode(int val) {
    BSTNode *node = (BSTNode*)malloc(sizeof(BSTNode));
    node->data = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

BSTNode* insertBST(BSTNode *root, int key) {
    if (root == NULL) return createBSTNode(key);
    if (key < root->data) {
        root->left = insertBST(root->left, key);
    } else if (key > root->data) {
        root->right = insertBST(root->right, key);
    }
    return root;
}

int searchBST(BSTNode *root, int key) {
    if (root == NULL) return 0;
    if (key == root->data) return 1;
    if (key < root->data) return searchBST(root->left, key);
    return searchBST(root->right, key);
}

BSTNode* findMinNode(BSTNode *node) {
    while (node != NULL && node->left != NULL) {
        node = node->left;
    }
    return node;
}

BSTNode* deleteBST(BSTNode *root, int key) {
    if (root == NULL) return NULL;

    if (key < root->data) {
        root->left = deleteBST(root->left, key);
    } else if (key > root->data) {
        root->right = deleteBST(root->right, key);
    } else {
        /* Case 1 & 2: No child or one child */
        if (root->left == NULL) {
            BSTNode *temp = root->right;
            free(root);
            return temp;
        }
        if (root->right == NULL) {
            BSTNode *temp = root->left;
            free(root);
            return temp;
        }

        /* Case 3: Two children -> replace with inorder successor */
        BSTNode *succ = findMinNode(root->right);
        root->data = succ->data;
        root->right = deleteBST(root->right, succ->data);
    }
    return root;
}

void inorderBST(BSTNode *root) {
    if (root == NULL) return;
    inorderBST(root->left);
    printf("%d ", root->data);
    inorderBST(root->right);
}

int main() {
    BSTNode *root = NULL;
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++) {
        root = insertBST(root, keys[i]);
    }

    printf("Initial Inorder: ");
    inorderBST(root);
    printf("\n");

    printf("Search 40: %s\n", searchBST(root, 40) ? "Found" : "Not Found");
    printf("Search 99: %s\n", searchBST(root, 99) ? "Found" : "Not Found");

    root = deleteBST(root, 20); /* Leaf node */
    printf("After deleting 20 (0 children): ");
    inorderBST(root);
    printf("\n");

    root = deleteBST(root, 30); /* Node with two children */
    printf("After deleting 30 (2 children): ");
    inorderBST(root);
    printf("\n");

    root = deleteBST(root, 50); /* Root with two children */
    printf("After deleting 50 (root): ");
    inorderBST(root);
    printf("\n");

    return 0;
}
