
#include <stdio.h>

int graph[100][100];
int visited[100];
int n;

void DFS(int current)
{
    printf("%d ", current);

    visited[current] = 1;

    for(int i = 0; i < n; i++)
    {
        if(graph[current][i] == 1 && visited[i] == 0)
        {
            DFS(i);
        }
    }
}

int main()
{
    int start;

    printf("Enter number of vertices: ");
    if(scanf("%d", &n) != 1 || n < 1 || n > 100)
    {
        fprintf(stderr, "Invalid number of vertices (expected 1-100).\n");
        return 1;
    }

    printf("Enter adjacency matrix:\n");

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            if(scanf("%d", &graph[i][j]) != 1)
            {
                fprintf(stderr, "Invalid adjacency matrix input.\n");
                return 1;
            }
        }
    }

    printf("Enter starting vertex: ");
    if(scanf("%d", &start) != 1 || start < 0 || start >= n)
    {
        fprintf(stderr, "Invalid starting vertex (expected 0-%d).\n", n - 1);
        return 1;
    }

    printf("DFS Traversal: ");

    DFS(start);

    return 0;
}
