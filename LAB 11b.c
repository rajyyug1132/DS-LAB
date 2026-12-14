/* Check whether a given graph is connected or not using Depth First Search (DFS)
   Graph is stored as an adjacency matrix, vertices numbered 0 to n-1 */
#include <stdio.h>
#define MAX 10

int visited[MAX];

void dfs(int adj[][MAX], int n, int v) {
    visited[v] = 1;
    printf("%d ", v);
    for (int i = 0; i < n; i++)
        if (adj[v][i] == 1 && !visited[i])
            dfs(adj, n, i);
}

/* Graph is connected if DFS from vertex 0 reaches every vertex */
int isConnected(int adj[][MAX], int n) {
    for (int i = 0; i < n; i++)
        visited[i] = 0;

    printf("DFS traversal from 0: ");
    dfs(adj, n, 0);
    printf("\n");

    for (int i = 0; i < n; i++)
        if (!visited[i])
            return 0;
    return 1;
}

int main() {
    int adj[MAX][MAX];
    int n, i, j;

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

    if (isConnected(adj, n))
        printf("The graph is connected.\n");
    else
        printf("The graph is not connected.\n");
    return 0;
}
