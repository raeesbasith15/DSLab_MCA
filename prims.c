#include <stdio.h>
#include <limits.h>

int main(void)
{
    int n, i, j, cost = 0, source = 0;

    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    int graph[n][n];
    int key[n], visited[n], parent[n];

    printf("Enter the adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    for (i = 0; i < n; i++) {
        key[i] = INT_MAX;
        visited[i] = 0;
        parent[i] = -1;
    }

    key[source] = 0;

    printf("Edges in the minimum spanning tree:\n");

    for (i = 0; i < n - 1; i++) {
        int u = -1;

        for (j = 0; j < n; j++) {
            if (!visited[j] && (u == -1 || key[j] < key[u])) {
                u = j;
            }
        }

        visited[u] = 1;

        for (j = 0; j < n; j++) {
            if (graph[u][j] != 0 && !visited[j] && graph[u][j] < key[j]) {
                key[j] = graph[u][j];
                parent[j] = u;
            }
        }

        if (parent[u] != -1) {
            printf("%d - %d\t%d\n", parent[u] + 1, u + 1, graph[u][parent[u]]);
            cost += graph[u][parent[u]];
        }
    }

    printf("Minimum cost = %d\n", cost);

    return 0;
}
