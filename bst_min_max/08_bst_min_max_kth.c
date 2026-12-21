#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node* createNode(int val) {
    Node *n = (Node*)malloc(sizeof(Node));
    n->data = val;
    n->left = NULL;
    n->right = NULL;
    return n;
}

Node* insert(Node *root, int key) {
    if (root == NULL) return createNode(key);
    if (key < root->data) root->left = insert(root->left, key);
    else if (key > root->data) root->right = insert(root->right, key);
    return root;
}

int findMin(Node *root) {
    while (root->left != NULL) root = root->left;
    return root->data;
}

int findMax(Node *root) {
    while (root->right != NULL) root = root->right;
    return root->data;
}

void kthSmallestUtil(Node *root, int k, int *count, int *ans, int *found) {
    if (root == NULL || *found) return;

    kthSmallestUtil(root->left, k, count, ans, found);

    (*count)++;
    if (*count == k) {
        *ans = root->data;
        *found = 1;
        return;
    }

    kthSmallestUtil(root->right, k, count, ans, found);
}

int kthSmallest(Node *root, int k) {
    int count = 0, ans = -1, found = 0;
    kthSmallestUtil(root, k, &count, &ans, &found);
    return ans;
}

int main() {
    Node *root = NULL;
    int arr[] = {53, 30, 72, 14, 39, 61, 84, 9, 23};
    int n = sizeof(arr) / sizeof(arr[0]);

    for (int i = 0; i < n; i++) {
        root = insert(root, arr[i]);
    }

    printf("Minimum Element: %d\n", findMin(root));
    printf("Maximum Element: %d\n", findMax(root));
    printf("3rd Smallest Element: %d\n", kthSmallest(root, 3));
    printf("6th Smallest Element: %d\n", kthSmallest(root, 6));

    return 0;
}
