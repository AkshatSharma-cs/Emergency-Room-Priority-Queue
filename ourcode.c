#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id;
    char name[50];
    int severity;      // 1 = most critical, 5 = least
    int arrivalOrder;  // smaller = arrived earlier
} Patient;

typedef struct {
    Patient heap[MAX];
    int size;
} MinHeap;

MinHeap pq;
int arrivalCounter = 0;
Patient history[MAX];
int historySize = 0;

// Comparator for heap ordering
int compare(Patient a, Patient b) {
    if (a.severity == b.severity)
        return a.arrivalOrder < b.arrivalOrder;
    return a.severity < b.severity;
}

// Swap helper
void swap(Patient *a, Patient *b) {
    Patient temp = *a;
    *a = *b;
    *b = temp;
}

// Heapify up
void heapifyUp(int index) {
    if (index == 0) return;
    int parent = (index - 1) / 2;
    if (!compare(pq.heap[parent], pq.heap[index])) {
        swap(&pq.heap[parent], &pq.heap[index]);
        heapifyUp(parent);
    }
}

// Heapify down
void heapifyDown(int index) {
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    int smallest = index;

    if (left < pq.size && !compare(pq.heap[smallest], pq.heap[left]))
        smallest = left;
    if (right < pq.size && !compare(pq.heap[smallest], pq.heap[right]))
        smallest = right;

    if (smallest != index) {
        swap(&pq.heap[smallest], &pq.heap[index]);
        heapifyDown(smallest);
    }
}

// Add patient
void addPatient(int id, char name[], int severity) {
    Patient p;
    p.id = id;
    strcpy(p.name, name);
    p.severity = severity;
    p.arrivalOrder = arrivalCounter++;

    pq.heap[pq.size] = p;
    pq.size++;
    heapifyUp(pq.size - 1);

    printf("Patient added: %s (Severity %d)\n", name, severity);
}

// Peek next patient
void peekNextPatient() {
    if (pq.size == 0) {
        printf("No patients in queue.\n");
        return;
    }
    Patient p = pq.heap[0];
    printf("Next Patient: %s (ID %d, Severity %d)\n", p.name, p.id, p.severity);
}

// Attend next patient
void attendNextPatient() {
    if (pq.size == 0) {
        printf("No patients to attend.\n");
        return;
    }
    Patient p = pq.heap[0];
    pq.heap[0] = pq.heap[pq.size - 1];
    pq.size--;
    heapifyDown(0);

    history[historySize++] = p;

    printf("Attending: %s (ID %d, Severity %d)\n", p.name, p.id, p.severity);
}

// Update severity
void updateSeverity(int id, int newSeverity) {
    int found = 0;
    for (int i = 0; i < pq.size; i++) {
        if (pq.heap[i].id == id) {
            pq.heap[i].severity = newSeverity;
            heapifyUp(i);
            heapifyDown(i);
            found = 1;
            break;
        }
    }
    if (found) printf("Updated severity for Patient ID %d to %d\n", id, newSeverity);
    else printf("Patient ID %d not found.\n", id);
}

// Show attend order
void showAttendOrder() {
    if (historySize == 0) {
        printf("No patients attended yet.\n");
        return;
    }
    printf("\nAttend Order:\n");
    for (int i = 0; i < historySize; i++) {
        printf("ID %d | %s | Severity %d\n", history[i].id, history[i].name, history[i].severity);
    }
}

int main() {
    pq.size = 0;
    int choice;

    do {
        printf("\n====== Emergency Room Triage System ======\n");
        printf("1. Add Patient\n");
        printf("2. Peek Next Patient\n");
        printf("3. Attend Next Patient\n");
        printf("4. Update Patient Severity\n");
        printf("5. Show Attend Order\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int id, severity;
            char name[50];
            printf("Enter Patient ID: "); scanf("%d", &id);
            printf("Enter Patient Name: "); scanf("%s", name);
            printf("Enter Severity (1=Critical, 5=Normal): "); scanf("%d", &severity);
            addPatient(id, name, severity);
        }
        else if (choice == 2) {
            peekNextPatient();
        }
        else if (choice == 3) {
            attendNextPatient();
        }
        else if (choice == 4) {
            int id, severity;
            printf("Enter Patient ID to update: "); scanf("%d", &id);
            printf("Enter new Severity (1-5): "); scanf("%d", &severity);
            updateSeverity(id, severity);
        }
        else if (choice == 5) {
            showAttendOrder();
        }

    } while (choice != 0);

    printf("Exiting Emergency Room System.\n");
    return 0;
}
