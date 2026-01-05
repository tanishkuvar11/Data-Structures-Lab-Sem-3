#include <stdio.h>
#define SIZE 5   // Maximum size of the queue

int queue[SIZE];
int front = -1, rear = -1;

// Function to check if the queue is full
int isFull() {
    if ((front == 0 && rear == SIZE - 1) || (front == rear + 1))
        return 1;
    return 0;
}

// Function to check if the queue is empty
int isEmpty() {
    if (front == -1)
        return 1;
    return 0;
}

// Function to insert an element into the queue
void enqueue(int value) {
    if (isFull()) {
        printf("Queue is Full\n");
        return;
    }
    if (front == -1)  // first insertion
        front = 0;
    rear = (rear + 1) % SIZE;
    queue[rear] = value;
    printf("Inserted %d\n", value);
}

// Function to delete an element from the queue
void dequeue() {
    if (isEmpty()) {
        printf("Queue is Empty\n");
        return;
    }
    printf("Deleted %d\n", queue[front]);
    if (front == rear) {
        // Queue becomes empty
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % SIZE;
    }
}

// Function to display the elements of the queue
void display() {
    int i;
    if (isEmpty()) {
        printf("Queue is Empty\n");
        return;
    }
    printf("Queue elements are: ");
    for (i = front; i != rear; i = (i + 1) % SIZE)
        printf("%d ", queue[i]);
    printf("%d\n", queue[i]);  // print last element
}

int main() {
    int choice, value;

    while (1) {
        printf("\n--- Circular Queue Menu ---\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                enqueue(value);
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
}