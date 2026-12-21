#include <stdio.h>
#include <stdlib.h>

#define MAX_Q 100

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

int height(Node *root) {
    if (root == NULL) return -1; /* Height in terms of edges */
    int lh = height(root->left);
    int rh = height(root->right);
    return 1 + (lh > rh ? lh : rh);
}

void levelOrder(Node *root) {
    if (root == NULL) {
        printf("Tree is empty.\n");
        return;
    }
    Node *queue[MAX_Q];
    int front = 0, rear = 0;
    queue[rear++] = root;

    printf("Level-Order Traversal: ");
    while (front < rear) {
        Node *curr = queue[front++];
        printf("%d ", curr->data);
        if (curr->left != NULL && rear < MAX_Q) queue[rear++] = curr->left;
        if (curr->right != NULL && rear < MAX_Q) queue[rear++] = curr->right;
    }
    printf("\n");
}

void freeTree(Node *root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    Node *root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->left->left->left = createNode(6);

    levelOrder(root);
    printf("Tree Height (edges): %d\n", height(root));

    freeTree(root);
    return 0;
}
