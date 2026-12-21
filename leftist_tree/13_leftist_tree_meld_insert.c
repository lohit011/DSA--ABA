#include <stdio.h>
#include <stdlib.h>

typedef struct LNode {
    int key;
    int npl;
    struct LNode *left;
    struct LNode *right;
} LNode;

int getNpl(LNode *node) {
    return (node == NULL) ? -1 : node->npl;
}

LNode* createLNode(int key) {
    LNode *node = (LNode*)malloc(sizeof(LNode));
    node->key = key;
    node->npl = 0;
    node->left = NULL;
    node->right = NULL;
    return node;
}

LNode* meld(LNode *h1, LNode *h2) {
    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;

    if (h1->key > h2->key) {
        LNode *temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = meld(h1->right, h2);

    if (getNpl(h1->left) < getNpl(h1->right)) {
        LNode *temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    h1->npl = getNpl(h1->right) + 1;
    return h1;
}

LNode* insertLeftist(LNode *root, int key) {
    LNode *single = createLNode(key);
    return meld(root, single);
}

void preorderLeftist(LNode *root) {
    if (root == NULL) return;
    printf("(%d, npl=%d) ", root->key, root->npl);
    preorderLeftist(root->left);
    preorderLeftist(root->right);
}

int main() {
    LNode *h1 = NULL;
    int keys1[] = {10, 20, 30, 40};
    for (int i = 0; i < 4; i++) {
        h1 = insertLeftist(h1, keys1[i]);
    }

    LNode *h2 = NULL;
    int keys2[] = {5, 15, 25};
    for (int i = 0; i < 3; i++) {
        h2 = insertLeftist(h2, keys2[i]);
    }

    printf("Tree H1 Preorder: ");
    preorderLeftist(h1);
    printf("\n");

    printf("Tree H2 Preorder: ");
    preorderLeftist(h2);
    printf("\n");

    LNode *merged = meld(h1, h2);
    printf("Melded Min-Leftist Tree Preorder: ");
    preorderLeftist(merged);
    printf("\n");
    printf("Current Minimum Element: %d\n", merged->key);

    return 0;
}
