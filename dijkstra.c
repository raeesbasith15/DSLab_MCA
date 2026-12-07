#include <stdio.h>

#define INF 99999

int main(void)
{
    int n, i, j, source;
    int cost[20][20], distance[20], visited[20], predecessor[20];

    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    printf("Enter the adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            scanf("%d", &cost[i][j]);
    }

    printf("Enter the source vertex: ");
    scanf("%d", &source);

    for (i = 0; i < n; i++) {
        distance[i] = cost[source][i];
        visited[i] = 0;
        predecessor[i] = source;
    }

    distance[source] = 0;
    visited[source] = 1;

    for (i = 1; i < n; i++) {
        int current = -1;

        for (j = 0; j < n; j++) {
            if (!visited[j] && (current == -1 || distance[j] < distance[current]))
                current = j;
        }

        if (current == -1)
            break;

        visited[current] = 1;

        for (j = 0; j < n; j++) {
            if (!visited[j] && cost[current][j] != 0 &&
                cost[current][j] != INF &&
                distance[current] + cost[current][j] < distance[j]) {
                distance[j] = distance[current] + cost[current][j];
                predecessor[j] = current;
            }
        }
    }

    printf("\nShortest distances from vertex %d:\n", source);
    for (i = 0; i < n; i++) {
        printf("To vertex %d = %d\n", i,
               distance[i] >= INF ? INF : distance[i]);
    }

    return 0;
}
