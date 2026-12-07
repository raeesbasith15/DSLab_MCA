
#include <stdio.h>

int main()
{
    int n, start;
    int graph[100][100];
    int visited[100] = {0};
    int queue[100];

    int front = 0, rear = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            scanf("%d", &graph[i][j]);
        }
    }

    // Display actual graph connections
    printf("\nGraph connections:\n");

    for(int i = 0; i < n; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(graph[i][j] == 1)
            {
                printf("(%d) -------- (%d)\n", i, j);
            }
        }
    }

    printf("\nEnter starting vertex: ");
    scanf("%d", &start);

    visited[start] = 1;
    queue[rear++] = start;

    printf("\nBFS Traversal: ");

    while(front < rear)
    {
        int current = queue[front++];

        printf("%d ", current);

        for(int i = 0; i < n; i++)
        {
            if(graph[current][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }

    return 0;
}
