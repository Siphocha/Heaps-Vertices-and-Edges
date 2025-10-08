#include <stdio.h>
#include <stdlib.h>


#define MAX_SIZE 100

//Define the task before anything
typedef struct {
    char name;
    int priority;
} Task;

//heap is under a task but isnt a task by definition.
Task heap[MAX_SIZE];
int heapSize = 0;


void swap(Task *a, Task *b) {
    Task temp = *a;
    *a = *b;
    *b = temp;
}

void maxHeaping(int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heapSize && heap[left].priority > heap[largest].priority)
        largest = left;

    if (right < heapSize && heap[right].priority > heap[largest].priority)
        largest = right;

    if (largest != i) {
        swap(&heap[i], &heap[largest]);
        maxHeaping(largest);
    }
}

void buildMaxHeap(Task arr[], int n) {
    for (int i = 0; i < n; i++) {
        heap[i] = arr[i];
    }
    heapSize = n;

    for (int i = (heapSize - 1) / 2; i >= 0; i--) {
        maxHeaping(i);
    }
}

void insertTask(char name, int priority) {
    if (heapSize >= MAX_SIZE) {
        printf("Heap is full!\n");
        return;
    }

    heap[heapSize].name = name;
    heap[heapSize].priority = priority;
    int i = heapSize;
    heapSize++;

    while (i > 0 && heap[(i - 1) / 2].priority < heap[i].priority) {
        swap(&heap[i], &heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void deleteMax() {
    if (heapSize <= 0) {
        printf("Heap is empty!\n");
        return;
    }

    heap[0] = heap[heapSize - 1];
    heapSize--;
    maxHeaping(0);
}

int TaskIndexFinder(int priority) {
    for (int i = 0; i < heapSize; i++) {
        if (heap[i].priority == priority) {
            return i;
        }
    }
    return -1;
}

void deleteTask(int priority) {
    int index = TaskIndexFinder(priority);
    if (index == -1) {
        //just incase somehow someone asks something thats not not on the tasks
        printf("Task %d not found!\n", priority);
        return;
    }

    heap[index] = heap[heapSize - 1];
    heapSize--;
    maxHeaping(index);
}

void printHeap() {
    //Function for printing out its state constantly 
    printf("Current Heap: ");
    for (int i = 0; i < heapSize; i++) {
        printf("%c(%d) ", heap[i].name, heap[i].priority);
    }
    printf("\n");
}

int main() {
    printf("!!!!!! TASK SCHEDULING !!!!!!");
    
    //Initial task we using that was given
    Task initialTasks[] = {
        {'A', 21}, {'B', 18}, {'C', 85}, {'D', 15}, {'E', 36},
        {'F', 75}, {'G', 63}, {'H', 65}, {'I', 90}, {'J', 70}, {'K', 89}
    };
    int n = sizeof(initialTasks) / sizeof(initialTasks[0]);

    printf("- Build max-heap from initial tasks:\n");
    buildMaxHeap(initialTasks, n);
    printHeap();

    printf("\n- Insert new high-priority task with priority 96:\n");
    //We directly putting in the insertion. 
    insertTask('L', 96);
    printHeap();

    printf("\n- Removing task with priority 96 (cancelled):\n");
    //Hardcoded this because why even make it recursive? It's 96 which needs to go
    deleteTask(96);
    printHeap();

    return 0;
}