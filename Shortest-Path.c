#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX 100
#define INF 99999

//need a struct for the edge.
struct Edge {
    int src, dest, weight;
};

void runningSample() {
    //The baseline and preferede run. It is positive ints here, negatives next stage.
    printf("\nSAMPLE NETWORK FOR SHOWCASING:\n");
    int V = 6, E = 8;
    struct Edge edges[MAX] = {
        {0, 1, 4}, {0, 2, 2}, {1, 2, 1}, {1, 3, 5},
        {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {4, 5, 3}
    };
    
    int source = 0;
    int dist[MAX], pred[MAX], i, j;

    for (i = 0; i < V; i++) {
        dist[i] = INF;
        pred[i] = -1;
    }
    dist[source] = 0;

    for (i = 1; i <= V - 1; i++) {
        for (j = 0; j < E; j++) {
            int u = edges[j].src, v = edges[j].dest, w = edges[j].weight;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pred[v] = u;
            }
        }
    }

    printf("From City 0:\n");
    for (i = 0; i < V; i++) {
        if (i == source) continue;
        if (dist[i] == INF) {
            printf("City %d: No paths\n", i);
        } else {
            printf("City %d: Cost=%d, Path=", i, dist[i]);
            int path[MAX], count = 0, current = i;
            while (current != -1) {
                path[count++] = current;
                current = pred[current];
            }
            for (j = count - 1; j >= 0; j--) {
                printf("%d", path[j]);
                if (j > 0) printf("->");
            }
            printf("\n");
        }
    }
}

void runNegativeTest() {
    //Just incase. We make in negatives too for both positive and negative checks.
    printf("\nNEGATIVE WEIGHT TEST:\n");
    int V = 4, E = 5;
    struct Edge edges[MAX] = {
        {0, 1, 4}, {0, 2, 5}, {1, 2, -2}, {1, 3, 6}, {2, 3, 3}
    };
    
    int source = 0;
    int dist[MAX], pred[MAX], i, j;

    for (i = 0; i < V; i++) {
        dist[i] = INF;
        pred[i] = -1;
    }
    dist[source] = 0;

    for (i = 1; i <= V - 1; i++) {
        for (j = 0; j < E; j++) {
            int u = edges[j].src, v = edges[j].dest, w = edges[j].weight;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pred[v] = u;
            }
        }
    }

    //Check for negative cycle.
    for (j = 0; j < E; j++) {
        int u = edges[j].src, v = edges[j].dest, w = edges[j].weight;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            printf("Negative cycle detected!\n");
            return;
        }
    }

    printf("No negative cycle! WE ARE valid!!!! results are:\n");
    for (i = 0; i < V; i++) {
        if (i == source) continue;
        printf("City %d: Cost=%d\n", i, dist[i]);
    }
}

//For custom running once 3 is pressed.
void runCustom() {
    int V, E;
    struct Edge edges[MAX];
    int i, j;

    printf("\nCUSTOM NETWORK:\n");
    printf("Cities: ");
    scanf("%d", &V);
    printf("Roads: ");
    scanf("%d", &E);

    printf("Enter roads (src dest cost):\n");
    for (i = 0; i < E; i++) {
        printf("Road %d: ", i + 1);
        scanf("%d %d %d", &edges[i].src, &edges[i].dest, &edges[i].weight);
    }

    int source = 0;
    int dist[MAX], pred[MAX];

    for (i = 0; i < V; i++) {
        dist[i] = INF;
        pred[i] = -1;
    }
    dist[source] = 0;

    for (i = 1; i <= V - 1; i++) {
        for (j = 0; j < E; j++) {
            int u = edges[j].src, v = edges[j].dest, w = edges[j].weight;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pred[v] = u;
            }
        }
    }

    for (j = 0; j < E; j++) {
        //Detection of negative cycle from the weights and edges
        int u = edges[j].src, v = edges[j].dest, w = edges[j].weight;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            printf("Negative cycle detected!\n");
            return;
        }
    }

    printf("Results from City 0:\n");
    for (i = 0; i < V; i++) {
        if (i == source) continue;
        if (dist[i] == INF) {
            printf("City %d: No path\n", i);
        } else {
            printf("City %d: Cost=%d\n", i, dist[i]);
        }
    }
}

int main() {
    //main function for running everything through like usual
    int choice;
    
    printf("1. Sample\n2. Negative Test\n3. Custom\nChoice: ");
    scanf("%d", &choice);
    
    switch(choice) {
        case 1: runningSample(); break;
        case 2: runNegativeTest(); break;
        case 3: runCustom(); break;
        default: runningSample();
    }
    
    return 0;
}