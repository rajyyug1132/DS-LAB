/* Graph traversal using Breadth First Search (BFS)
   Graph is stored as an adjacency matrix, vertices numbered 0 to n-1 */
#include <stdio.h>
#define MAX 10

void bfs(int adj[][MAX], int n, int start) {
    int queue[MAX], front = 0, rear = -1;
    int visited[MAX] = {0};
    int v, i;

    queue[++rear] = start;      /* enqueue start vertex */
    visited[start] = 1;

    printf("BFS traversal from %d: ", start);
    while (front <= rear) {     /* while queue is not empty */
        v = queue[front++];     /* dequeue */
        printf("%d ", v);
        for (i = 0; i < n; i++) {
            if (adj[v][i] == 1 && !visited[i]) {
                queue[++rear] = i;
                visited[i] = 1;
            }
        }
    }
    printf("\n");

    for (i = 0; i < n; i++)
        if (!visited[i])
            printf("Vertex %d is not reachable from %d\n", i, start);
}

int main() {
    int adj[MAX][MAX];
    int n, i, j, start;

    printf("Enter number of vertices (max %d): ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 0;
    }
    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &adj[i][j]);

    printf("Enter starting vertex: ");
    scanf("%d", &start);
    if (start < 0 || start >= n) {
        printf("Invalid starting vertex.\n");
        return 0;
    }
    bfs(adj, n, start);
    return 0;
}
