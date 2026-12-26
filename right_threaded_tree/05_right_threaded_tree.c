#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
    int rthread; // 1 = right is inorder successor thread, 0 = real right child
};

struct node* createNode(int val) {
    struct node *n = (struct node*)malloc(sizeof(struct node));
    n->data = val;
    n->left = n->right = NULL;
    n->rthread = 0;
    return n;
}

struct node* insert(struct node *root, int val) {
    struct node *curr = root, *parent = NULL;
    while (curr != NULL) {
        parent = curr;
        if (val < curr->data) {
            curr = curr->left;
        } else if (val > curr->data) {
            if (!curr->rthread)
                curr = curr->right;
            else
                break;
        } else {
            return root; // duplicate ignored
        }
    }

    struct node *n = createNode(val);
    if (parent == NULL) {
        return n;
    }
    if (val < parent->data) {
        parent->left = n;
        n->right = parent;
        n->rthread = 1; // thread to inorder successor
    } else {
        n->right = parent->right;
        n->rthread = parent->rthread;
        parent->right = n;
        parent->rthread = 0; // n is now real right child
    }
    return root;
}

struct node* leftmost(struct node *n) {
    while (n != NULL && n->left != NULL)
        n = n->left;
    return n;
}

void inorder(struct node *root) {
    struct node *curr = leftmost(root);
    while (curr != NULL) {
        printf("%d ", curr->data);
        if (curr->rthread)
            curr = curr->right; // follow thread
        else
            curr = leftmost(curr->right);
    }
    printf("\n");
}

int main() {
    struct node *root = NULL;
    int vals[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++)
        root = insert(root, vals[i]);

    printf("Right-threaded inorder: ");
    inorder(root);
    return 0;
}
