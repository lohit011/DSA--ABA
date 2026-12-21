#include <stdio.h>
#include <stdlib.h>

typedef struct TNode {
    int data;
    struct TNode *left;
    struct TNode *right;
    int rthread;
} TNode;

TNode* createNode(int val) {
    TNode *node = (TNode*)malloc(sizeof(TNode));
    node->data = val;
    node->left = NULL;
    node->right = NULL;
    node->rthread = 0;
    return node;
}

TNode* insertNode(TNode *root, int key) {
    TNode *curr = root, *parent = NULL;
    while (curr != NULL) {
        if (key == curr->data) return root;
        parent = curr;
        if (key < curr->data) {
            curr = curr->left;
        } else {
            if (curr->rthread == 0) curr = curr->right;
            else break;
        }
    }

    TNode *newNode = createNode(key);
    if (parent == NULL) return newNode;

    if (key < parent->data) {
        parent->left = newNode;
        newNode->right = parent;
        newNode->rthread = 1;
    } else {
        newNode->right = parent->right;
        newNode->rthread = parent->rthread;
        parent->right = newNode;
        parent->rthread = 0;
    }
    return root;
}

TNode* searchThreaded(TNode *root, int key, int *steps) {
    TNode *curr = root;
    *steps = 0;
    while (curr != NULL) {
        (*steps)++;
        if (key == curr->data) return curr;
        if (key < curr->data) {
            curr = curr->left;
        } else {
            if (curr->rthread == 0) curr = curr->right;
            else break;
        }
    }
    return NULL;
}

void printThreads(TNode *root) {
    if (root == NULL) return;
    printThreads(root->left);
    if (root->rthread == 1) {
        printf("Node %2d -> Thread to successor %d\n",
               root->data, root->right ? root->right->data : -1);
    }
    if (root->rthread == 0) {
        printThreads(root->right);
    }
}

int main() {
    TNode *root = NULL;
    int values[] = {45, 25, 65, 15, 35, 55, 75};
    for (int i = 0; i < 7; i++) {
        root = insertNode(root, values[i]);
    }

    printf("Right Threads in Tree:\n");
    printThreads(root);

    int queries[] = {35, 90};
    for (int i = 0; i < 2; i++) {
        int steps = 0;
        TNode *found = searchThreaded(root, queries[i], &steps);
        if (found) {
            printf("Search %d: Found in %d step(s) (rthread=%d)\n",
                   queries[i], steps, found->rthread);
        } else {
            printf("Search %d: Not Found after %d step(s)\n", queries[i], steps);
        }
    }

    return 0;
}
