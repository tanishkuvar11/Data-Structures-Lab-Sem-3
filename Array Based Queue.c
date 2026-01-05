#include <stdio.h>
#include <string.h>

#define MAX 5

int front = -1, rear = -1;
int docID[MAX];
char docName[MAX][30];

// Check if queue is full
int isFull() {
    return rear == MAX - 1;
}

// Check if queue is empty
int isEmpty() {
    return front == -1 || front > rear;
}

// Add a new print job
void enqueue(int id, char name[]) {
    if (isFull()) {
        printf("\nQueue is full! Cannot add more jobs.\n");
        return;
    }

    if (front == -1) // first insertion
        front = 0;

    rear++;
    docID[rear] = id;
    strcpy(docName[rear], name);

    printf("Added job: [ID: %d, Name: %s]\n", id, name);
}

// Remove and print the next job
void dequeue() {
    if (isEmpty()) {
        printf("\nQueue is empty! No job to print.\n");
        return;
    }

    printf("Printing job: [ID: %d, Name: %s]\n", docID[front], docName[front]);
    front++;

    if (front > rear) // queue becomes empty
        front = rear = -1;
}

// Display all jobs in queue
void display() {
    if (isEmpty()) {
        printf("\nQueue is empty.\n");
        return;
    }

    printf("\nCurrent Printer Queue:\n");
    for (int i = front; i <= rear; i++) {
        printf("  [ID: %d, Name: %s]\n", docID[i], docName[i]);
    }
}

// ---------------- MAIN ----------------
int main() {
    int choice, id;
    char name[30];

    while (1) {
        printf("\n=== PRINTER QUEUE (ARRAY-BASED) ===\n");
        printf("1. Add Print Job (Enqueue)\n");
        printf("2. Print Next Job (Dequeue)\n");
        printf("3. Display Queue\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter Document ID: ");
                scanf("%d", &id);
                getchar();
                printf("Enter Document Name: ");
                gets(name);
                enqueue(id, name);
                break;

            case 2:
                dequeue();
                break;

            case 3:
                display();
                break;

            case 4:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}