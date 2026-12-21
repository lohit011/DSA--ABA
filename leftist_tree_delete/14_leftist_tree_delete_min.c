#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int priority;
    int npl;
    struct Node *left;
    struct Node *right;
} Node;

int nplOf(Node *n) {
    return (n == NULL) ? -1 : n->npl;
}

Node* newNode(int p) {
    Node *n = (Node*)malloc(sizeof(Node));
    n->priority = p;
    n->npl = 0;
    n->left = NULL;
    n->right = NULL;
    return n;
}

Node* meld(Node *h1, Node *h2) {
    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;

    if (h1->priority > h2->priority) {
        Node *tmp = h1;
        h1 = h2;
        h2 = tmp;
    }

    h1->right = meld(h1->right, h2);

    if (nplOf(h1->left) < nplOf(h1->right)) {
        Node *tmp = h1->left;
        h1->left = h1->right;
        h1->right = tmp;
    }

    h1->npl = nplOf(h1->right) + 1;
    return h1;
}

Node* pushPriority(Node *root, int p) {
    return meld(root, newNode(p));
}

Node* popMin(Node *root, int *removedVal) {
    if (root == NULL) {
        *removedVal = -1;
        return NULL;
    }
    *removedVal = root->priority;
    Node *newRoot = meld(root->left, root->right);
    free(root);
    return newRoot;
}

int main() {
    Node *pq = NULL;
    int priorities[] = {30, 10, 50, 5, 25, 15};
    int n = sizeof(priorities) / sizeof(priorities[0]);

    printf("Inserting priorities: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", priorities[i]);
        pq = pushPriority(pq, priorities[i]);
    }
    printf("\n");

    printf("Extracting in ascending priority order (deleteMin): ");
    while (pq != NULL) {
        int val;
        pq = popMin(pq, &val);
        printf("%d ", val);
    }
    printf("\n");

    return 0;
}
