#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for each patient
struct Patient {
    char name[50];
    int age;
    int priority;
    struct Patient* next;
};

struct Patient *front = NULL, *rear = NULL;

// Function to add a patient to the queue (enqueue)
void enqueue(char name[], int age, int priority) {
    struct Patient* newPatient = (struct Patient*)malloc(sizeof(struct Patient));

    strcpy(newPatient->name, name);
    newPatient->age = age;
    newPatient->priority = priority;
    newPatient->next = NULL;

    if (rear == NULL) {
        // Empty queue
        front = rear = newPatient;
    } else {
        rear->next = newPatient;
        rear = newPatient;
    }

    printf("Patient %s (Age: %d, Priority: %d) added to the queue.\n", name, age, priority);
}

// Function to remove a patient from the queue (dequeue)
void dequeue() {
    if (front == NULL) {
        printf("Queue is Empty.\n");
        return;
    }

    struct Patient* temp = front;
    printf("Patient %s (Age: %d, Priority: %d) removed from the queue.\n",
           front->name, front->age, front->priority);

    front = front->next;

    if (front == NULL)
        rear = NULL; // queue became empty

    free(temp);
}

// Function to display the queue
void display() {
    if (front == NULL) {
        printf("Queue is Empty.\n");
        return;
    }

    struct Patient* temp = front;
    printf("\n--- Patient Queue ---\n");
    while (temp != NULL) {
        printf("Name: %s | Age: %d | Priority: %d\n", temp->name, temp->age, temp->priority);
        temp = temp->next;
    }
    printf("---------------------\n");
}

int main() {
    int choice, age, priority;
    char name[50];

    while (1) {
        printf("\n--- Patient Queue Menu ---\n");
        printf("1. Add Patient (Enqueue)\n");
        printf("2. Serve Patient (Dequeue)\n");
        printf("3. Display Queue\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to consume newline after scanf

        switch (choice) {
            case 1:
                printf("Enter Patient Name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0'; // remove newline
                printf("Enter Age: ");
                scanf("%d", &age);
                printf("Enter Priority (1-High, 2-Medium, 3-Low): ");
                scanf("%d", &priority);
                enqueue(name, age, priority);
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
                printf("Invalid choice.\n");
        }
    }
}
