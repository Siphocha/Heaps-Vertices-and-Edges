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
        printf("employee contacts not found", start);
    }
}

int main() {
    int i, j, suspect;

    printf("Enter number of employees (nodes): ");
    scanf("%d", &n);

    printf("\nEnter matrix of comm durations (0 if got none):\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("\nEnter employee ID (0 to %d): ", n - 1);
    scanf("%d", &suspect);

    bfs(suspect);

    return 0;
}