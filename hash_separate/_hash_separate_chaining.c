#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 7

typedef struct ChainNode {
    int key;
    struct ChainNode *next;
} ChainNode;

ChainNode* createChainNode(int key) {
    ChainNode *node = (ChainNode*)malloc(sizeof(ChainNode));
    node->key = key;
    node->next = NULL;
    return node;
}

void insertChaining(ChainNode *table[], int key) {
    int idx = key % TABLE_SIZE;
    ChainNode *newNode = createChainNode(key);
    newNode->next = table[idx];
    table[idx] = newNode;
}

int searchChaining(ChainNode *table[], int key, int *comparisons) {
    int idx = key % TABLE_SIZE;
    ChainNode *curr = table[idx];
    *comparisons = 0;

    while (curr != NULL) {
        (*comparisons)++;
        if (curr->key == key) {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

void displayChaining(ChainNode *table[]) {
    printf("\nHash Table (Separate Chaining):\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("Bucket [%d]: ", i);
        ChainNode *curr = table[i];
        while (curr != NULL) {
            printf("%d -> ", curr->key);
            curr = curr->next;
        }
        printf("NULL\n");
    }
    printf("\n");
}

void freeChaining(ChainNode *table[]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        ChainNode *curr = table[i];
        while (curr != NULL) {
            ChainNode *temp = curr;
            curr = curr->next;
            free(temp);
        }
        table[i] = NULL;
    }
}

int main() {
    ChainNode *table[TABLE_SIZE] = {NULL};
    int keys[] = {22, 15, 50, 8, 29, 36, 43};
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++) {
        insertChaining(table, keys[i]);
    }

    displayChaining(table);

    int comps = 0;
    printf("Search 29: %s (comparisons: %d)\n",
           searchChaining(table, 29, &comps) ? "Found" : "Not Found", comps);
    printf("Search 100: %s (comparisons: %d)\n",
           searchChaining(table, 100, &comps) ? "Found" : "Not Found", comps);

    freeChaining(table);
    return 0;
}
