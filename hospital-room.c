#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[20];
    int severity;
} Patient;

Patient heap[MAX_SIZE];
int heapSize = 0;

void swap(Patient *a, Patient *b) {
    Patient temp = *a;
    *a = *b;
    *b = temp;
}

void maxHeaping(int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heapSize && heap[left].severity > heap[largest].severity)
        largest = left;

    if (right < heapSize && heap[right].severity > heap[largest].severity)
        largest = right;

    if (largest != i) {
        swap(&heap[i], &heap[largest]);
        maxHeaping(largest);
    }
}

void buildMaxHeap(Patient arr[], int n) {
    for (int i = 0; i < n; i++) {
        heap[i] = arr[i];
    }
    heapSize = n;

    for (int i = (heapSize - 1) / 2; i >= 0; i--) {
        maxHeaping(i);
    }
}

void insertPatient(char *name, int severity) {
    if (heapSize >= MAX_SIZE) {
        printf("Heap is full! Cannot admit more patients.\n");
        return;
    }

    strcpy(heap[heapSize].name, name);
    heap[heapSize].severity = severity;
    int i = heapSize;
    heapSize++;

    while (i > 0 && heap[(i - 1) / 2].severity < heap[i].severity) {
        swap(&heap[i], &heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

Patient extractMax() {
    if (heapSize <= 0) {
        printf("No patients in the system!\n");
        Patient empty = {"", -1};
        return empty;
    }

    Patient maxPatient = heap[0];
    heap[0] = heap[heapSize - 1];
    heapSize--;
    maxHeaping(0);
    
    return maxPatient;
}

int findingPatientIndex(int severity) {
    //Simple numeric for patients
    for (int i = 0; i < heapSize; i++) {
        if (heap[i].severity == severity) {
            return i;
        }
    }
    return -1;
}

void removePatient(int severity) {
    int index = findingPatientIndex(severity);
    if (index == -1) {
        printf("Patient with severity %d not found!\n", severity);
        return;
    }

    heap[index] = heap[heapSize - 1];
    heapSize--;
    maxHeaping(index);
}

void printHeap() {
    printf("Current Patient Queue: ");
    for (int i = 0; i < heapSize; i++) {
        printf("%s(%d) ", heap[i].name, heap[i].severity);
    }
    printf("\n");
}

void printTreatmentOrder() {
    printf("Severe treatments first:\n");
    Patient tempHeap[MAX_SIZE];
    int tempSize = heapSize;
    
    //Create temporary copy
    for (int i = 0; i < heapSize; i++) {
        tempHeap[i] = heap[i];
    }
    
    int originalHeapSize = heapSize;
    
    while (heapSize > 0) {
        Patient patient = extractMax();
        printf("  - %s (Severity: %d)\n", patient.name, patient.severity);
    }
    
    //Restoring original heap
    heapSize = originalHeapSize;
    for (int i = 0; i < heapSize; i++) {
        heap[i] = tempHeap[i];
    }
}

int main() {
    printf("!!!!! HOSPITAL EMERGENCY ROOM TRIAGE SYSTEM !!!!!\n\n");
    
    //Initial patients with severity scores
    Patient initialPatients[] = {
        {"John Cena", 70}, {"Mariah Carey", 85}, {"David Bowie", 45},
        {"Fred Swaniker", 90}, {"Jerry Berry", 60}, {"David Wavid", 75}
    };
    int n = sizeof(initialPatients) / sizeof(initialPatients[0]);

    printf("1. Build original Max-heap:\n");
    buildMaxHeap(initialPatients, n);
    printHeap();

    printf("\n2. Treatment order extraction:\n");
    printTreatmentOrder();

    printf("\n3. New patient 'Emma' arrives with severity 96:\n");
    //put the test case in fully here
    insertPatient("Lungile", 96);
    printHeap();

    printf("\n4. Updated treatment order:\n");
    printTreatmentOrder();

    printf("\n5. Patient with severity 96 transferrence:\n");
    removePatient(96);
    printHeap();

    printf("\n6. Final treatment order:\n");
    printTreatmentOrder();

    return 0;
}