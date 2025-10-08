#include <stdio.h>
#include <stdlib.h>

//Priority que type so these become a necessity to state
#define MAX_VERTICES 100
#define MAX_EDGES 100

//Lets make these two strucs. They are necessary for the ranking and edges
typedef struct {
    int u, v, weight;
} Edge;

typedef struct {
    int parent;
    int rank;
} Subset;


Edge edges[MAX_EDGES];
Edge result[MAX_EDGES];
int adjacencies[MAX_VERTICES][MAX_VERTICES];
int vertexCount = 0, edgeCount = 0;

// Function to find set of an element i
int find(Subset subsets[], int i) {
    if (subsets[i].parent != i)
        subsets[i].parent = find(subsets, subsets[i].parent);
    return subsets[i].parent;
}

// Function to perform union of two sets
void Union(Subset subsets[], int x, int y) {
    int xroot = find(subsets, x);
    int yroot = find(subsets, y);

    if (subsets[xroot].rank < subsets[yroot].rank)
        subsets[xroot].parent = yroot;
    else if (subsets[xroot].rank > subsets[yroot].rank)
        subsets[yroot].parent = xroot;
    else {
        subsets[yroot].parent = xroot;
        subsets[xroot].rank++;
    }
}

//Comparison function for sorting edges by weight. 
int compareEdges(const void *a, const void *b) {
    Edge *edgeA = (Edge *)a;
    Edge *edgeB = (Edge *)b;
    return edgeA->weight - edgeB->weight;
}

//Finding MST using the Kruskal Algorithmic method
void kruskalMST() {
    int resultIndex = 0;
    int totalCost = 0;

    qsort(edges, edgeCount, sizeof(edges[0]), compareEdges);

    Subset *subsets = (Subset *)malloc(vertexCount * sizeof(Subset));

    for (int v = 0; v < vertexCount; v++) {
        subsets[v].parent = v;
        subsets[v].rank = 0;
    }

    for (int i = 0; i < edgeCount && resultIndex < vertexCount - 1; i++) {
        Edge nextEdge = edges[i];

        int x = find(subsets, nextEdge.u);
        int y = find(subsets, nextEdge.v);

        if (x != y) {
            result[resultIndex++] = nextEdge;
            totalCost += nextEdge.weight;
            Union(subsets, x, y);
        }
    }

    printf("\n!!!!! MINIMUM SPANNING TREE RESULTS !!!!!\n");
    printf("\nSelected roads to build:\n");
    printf("Road #  Village A  Village B  Cost\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < resultIndex; i++) {
        printf("  %d        V%d         V%d       %d\n", 
               i + 1, result[i].u + 1, result[i].v + 1, result[i].weight);
    }
    printf("-----------------------------------\n");
    printf("Total construction cost: %d\n", totalCost);

    free(subsets);
}

void initializeMatrix() {
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            adjacencies[i][j] = 0;
        }
    }
}

void addEdge(int u, int v, int weight) {
    adjacencies[u][v] = weight;
    adjacencies[v][u] = weight;
    
    edges[edgeCount].u = u;
    edges[edgeCount].v = v;
    edges[edgeCount].weight = weight;
    edgeCount++;
}

void printAdjacencyMatrix() {
    printf("\nAdjacency Matrix (Village Connection Costs):\n\n");
    printf("     ");
    for (int i = 0; i < vertexCount; i++) {
        printf("V%-3d", i + 1);
    }
    printf("\n");
    
    for (int i = 0; i < vertexCount; i++) {
        printf("V%-2d  ", i + 1);
        for (int j = 0; j < vertexCount; j++) {
            printf("%-4d", adjacencies[i][j]);
        }
        printf("\n");
    }
}

void getUserInput() {
    printf("Enter number of villages: ");
    scanf("%d", &vertexCount);
    
    initializeMatrix();
    
    printf("\nEnter road connections (Enter -1 -1 -1 to stop):\n");
    printf("Format: Village1 Village2 Cost\n");
    
    int u, v, cost;
    while (1) {
        printf("Enter connection: ");
        scanf("%d %d %d", &u, &v, &cost);
        
        if (u == -1 && v == -1 && cost == -1) {
            break;
        }
        
        if (u < 1 || u > vertexCount || v < 1 || v > vertexCount) {
            printf("Invalid village numbers! Villages should be between 1 and %d\n", vertexCount);
            continue;
        }
        
        addEdge(u - 1, v - 1, cost);
        printf("Added road: V%d - V%d (Cost: %d)\n", u, v, cost);
    }
}

int main() {
    printf("!!!!! VILLAGE ROOOAAADDDD !!!!!\n");
    printf("!!! MINIMUM SPANNING TREE USING KRUSKAL'S ALGORITHM !!!\n\n");

    int choice;
    printf("Choose method:\n");
    printf("1. Already made example\n");
    printf("2. Your custom data\n");
    printf("Enter choice (1 or 2): ");
    scanf("%d", &choice);

    if (choice == 1) {
        //Using predefined example
        vertexCount = 6;
        initializeMatrix();
        
        //Predefined edges!!!!!....Beautiful
        addEdge(0, 1, 4);
        addEdge(0, 2, 4);
        addEdge(1, 2, 2);
        addEdge(1, 3, 6);
        addEdge(2, 3, 8);
        addEdge(2, 4, 9);
        addEdge(3, 4, 9);
        addEdge(3, 5, 7);
        addEdge(4, 5, 10);
        addEdge(1, 4, 11);
        addEdge(0, 4, 15);
        
        printf("Example with 6 villages.\n");
    } else {
        //User input
        getUserInput();
    }

    printf("\nNumber of villages: %d\n", vertexCount);
    printf("Number of possible road connections: %d\n", edgeCount);

    printAdjacencyMatrix();
    kruskalMST();

    return 0;
}