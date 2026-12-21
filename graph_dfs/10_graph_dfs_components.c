#include <stdio.h>

#define MAX_V 20

void dfsUtil(int adj[MAX_V][MAX_V], int vertices, int u, int visited[MAX_V]) {
    visited[u] = 1;
    printf("%d ", u);

    for (int v = 0; v < vertices; v++) {
        if (adj[u][v] == 1 && !visited[v]) {
            dfsUtil(adj, vertices, v, visited);
        }
    }
}

void findConnectedComponents(int adj[MAX_V][MAX_V], int vertices) {
    int visited[MAX_V] = {0};
    int compCount = 0;

    for (int i = 0; i < vertices; i++) {
        if (!visited[i]) {
            compCount++;
            printf("Component %d (DFS): ", compCount);
            dfsUtil(adj, vertices, i, visited);
            printf("\n");
        }
    }
    printf("Total Connected Components: %d\n", compCount);
}

int main() {
    int vertices = 6;
    /* Two disconnected components: {0, 1, 2} and {3, 4}, plus isolated vertex {5} */
    int adj[MAX_V][MAX_V] = {
        /* 0  1  2  3  4  5 */
        {  0, 1, 1, 0, 0, 0 }, /* 0 */
        {  1, 0, 1, 0, 0, 0 }, /* 1 */
        {  1, 1, 0, 0, 0, 0 }, /* 2 */
        {  0, 0, 0, 0, 1, 0 }, /* 3 */
        {  0, 0, 0, 1, 0, 0 }, /* 4 */
        {  0, 0, 0, 0, 0, 0 }  /* 5 */
    };

    findConnectedComponents(adj, vertices);
    return 0;
}
