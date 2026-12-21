#include <stdio.h>
#include <stdlib.h>

#define MAX_V 20

void bfs(int adj[MAX_V][MAX_V], int vertices, int start) {
    int visited[MAX_V] = {0};
    int queue[MAX_V];
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS Traversal starting from vertex %d: ", start);
    while (front < rear) {
        int curr = queue[front++];
        printf("%d ", curr);

        for (int next = 0; next < vertices; next++) {
            if (adj[curr][next] == 1 && !visited[next]) {
                visited[next] = 1;
                queue[rear++] = next;
            }
        }
    }
    printf("\n");
}

int main() {
    int vertices = 6;
    int adj[MAX_V][MAX_V] = {
        /* 0  1  2  3  4  5 */
        {  0, 1, 1, 0, 0, 0 }, /* 0 */
        {  1, 0, 0, 1, 1, 0 }, /* 1 */
        {  1, 0, 0, 0, 1, 0 }, /* 2 */
        {  0, 1, 0, 0, 0, 1 }, /* 3 */
        {  0, 1, 1, 0, 0, 1 }, /* 4 */
        {  0, 0, 0, 1, 1, 0 }  /* 5 */
    };

    bfs(adj, vertices, 0);
    return 0;
}
