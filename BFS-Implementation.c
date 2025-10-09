#include <stdio.h>
#include <stdlib.h>

#define MAX 100

//matrix representation values 
int graph[MAX][MAX];
int visited[MAX];
//rare blank. It is num of employees.
int n; 

//First level BFS to find immediate contacts.
void bfs(int start) {
    int queue[MAX], front = 0, rear = 0;
    int i;
    
    //Reseting visited array
    for (i = 0; i < n; i++) {
        visited[i] = 0;
    }
    
    visited[start] = 1;
    queue[rear++] = start;
    
    int levelSize = 1; 
    int mostRisk = -1;
    int maxDur = -1;
    
    printf("\nImmediate contacts %d:\n", start);
    
    while (front < rear) {
        int current = queue[front++];
        levelSize--;
        
        for (i = 0; i < n; i++) {
            if (graph[current][i] > 0 && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
                
                //If current is the suspect, then i is next immediate contact
                if (current == start) {
                    printf("Employee %d (duration: %d min)\n", i, graph[current][i]);
                    if (graph[current][i] > maxDur) {
                        maxDur = graph[current][i];
                        mostRisk = i;
                    }
                }
            }
        }
        
        //Stop after processing the first level.
        if (levelSize == 0) {
            levelSize = rear - front;
            if (current == start) break; 
            //ONLY BREAKS ONCE IMMEDIATE CONATCTS ARE FINALISED
        }
    }

    if (mostRisk != -1) {
        printf("\nMost at-risk contact: Employee %d (duration: %d min)\n",
               mostRisk, maxDur);
    } else {
        printf("\nNo direct contacts for employees found... %d.\n", start);
    }
}

void loadSampleData() {
    n = 6; 
    
    //Initializing matrix with zeros
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
    }
    
    //Ready made communication durations
    graph[0][1] = 15;  //E0 - E1: 15 min
    graph[0][2] = 30;  //E0 - E2: 30 min
    graph[0][3] = 10;  //See the logic?
    graph[1][4] = 25;  
    graph[1][5] = 45;  
    graph[2][5] = 20;  
    graph[3][4] = 60; 
    
    //Making symmetric (undirected graph)
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (graph[i][j] > 0) {
                graph[j][i] = graph[i][j];
            }
        }
    }
}

int main() {
    int i, j, suspect;
    int choice;

    printf("Innput method:\n");
    printf("1. Using sample data\n");
    printf("Enter choice (1 or 2): ");
    scanf("%d", &choice);

    if (choice == 1) {
        loadSampleData();
        printf("\nSample data loaded up with %d employees.\n", n);
        printf("Communication matrix:\n");
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                printf("%3d ", graph[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("Enter number of employees (our nodes): ");
        scanf("%d", &n);

        printf("\nEnter matrix of communication amount (duration):\n");
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                scanf("%d", &graph[i][j]);
            }
        }
    }

    printf("\nEnter suspected employee ID (0 to %d): ", n - 1);
    scanf("%d", &suspect);

    bfs(suspect);

    return 0;
}