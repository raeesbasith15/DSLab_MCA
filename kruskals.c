#include <stdio.h>
#include <stdlib.h>

struct Edge {
    int source;
    int destination;
    int weight;
};

struct Subset {
    int parent;
    int rank;
};

int find(struct Subset subsets[], int vertex)
{
    if (subsets[vertex].parent != vertex)
        subsets[vertex].parent = find(subsets, subsets[vertex].parent);
    return subsets[vertex].parent;
}

void unionSets(struct Subset subsets[], int source, int destination)
{
    int rootSource = find(subsets, source);
    int rootDestination = find(subsets, destination);

    if (subsets[rootSource].rank < subsets[rootDestination].rank)
        subsets[rootSource].parent = rootDestination;
    else if (subsets[rootSource].rank > subsets[rootDestination].rank)
        subsets[rootDestination].parent = rootSource;
    else {
        subsets[rootDestination].parent = rootSource;
        subsets[rootSource].rank++;
    }
}

int compareEdges(const void *first, const void *second)
{
    const struct Edge *edge1 = (const struct Edge *)first;
    const struct Edge *edge2 = (const struct Edge *)second;
    return edge1->weight - edge2->weight;
}

int main(void)
{
    int vertices, edgeCount, i;
    int cost = 0;

    printf("Enter the number of vertices: ");
    scanf("%d", &vertices);

    printf("Enter the number of edges: ");
    scanf("%d", &edgeCount);

    struct Edge *edges = malloc(edgeCount * sizeof(struct Edge));
    struct Subset *subsets = malloc(vertices * sizeof(struct Subset));

    if (edges == NULL || subsets == NULL) {
        printf("Memory allocation failed.\n");
        free(edges);
        free(subsets);
        return 1;
    }

    printf("Enter source, destination and weight of each edge:\n");
    for (i = 0; i < edgeCount; i++)
        scanf("%d %d %d", &edges[i].source, &edges[i].destination,
              &edges[i].weight);

    qsort(edges, edgeCount, sizeof(struct Edge), compareEdges);

    for (i = 0; i < vertices; i++) {
        subsets[i].parent = i;
        subsets[i].rank = 0;
    }

    printf("\nEdges in Minimum Cost Spanning Tree:\n");

    int selectedEdges = 0;
    for (i = 0; i < edgeCount && selectedEdges < vertices - 1; i++) {
        int sourceRoot = find(subsets, edges[i].source);
        int destinationRoot = find(subsets, edges[i].destination);

        if (sourceRoot != destinationRoot) {
            printf("%d -- %d  Weight: %d\n", edges[i].source,
                   edges[i].destination, edges[i].weight);
            cost += edges[i].weight;
            unionSets(subsets, sourceRoot, destinationRoot);
            selectedEdges++;
        }
    }

    if (selectedEdges != vertices - 1)
        printf("The graph is disconnected. MST does not exist.\n");
    else
        printf("Minimum cost: %d\n", cost);

    free(edges);
    free(subsets);
    return 0;
}
