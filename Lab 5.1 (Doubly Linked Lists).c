#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node* next;
    struct Node* prev;
} Node;

Node* head=NULL;
Node* tail=NULL;

Node* createNode(int data)
{
    Node* newNode=(Node*)malloc(sizeof(Node));
    newNode->data=data;
    newNode->next=NULL;
    newNode->prev=NULL;
    return newNode;
}

void insertAtRear(int data)
{
    Node* newNode=createNode(data);

    if(head==NULL)
    {
        head=tail=newNode;
        return;
    }

    tail->next=newNode;
    newNode->prev=tail;
    tail=newNode;
}

void deleteAtRear()
{
    if(tail==NULL)
    {
        printf("List is empty.\n");
        return;
    }

    Node* temp=tail;

    if(head==tail)
        head=tail=NULL;
    else
    {
        tail=tail->prev;
        tail->next=NULL;
    }

    printf("Deleted: %d\n", temp->data);
    free(temp);
}

void insertAtPosition(int pos, int data)
{
    Node *newNode = create(data);

    // Case 1: empty list
    if (head==NULL)
    {
        head = tail = newNode;
        return;
    }

    // Case 2: insert at head (pos = 0)
    if (pos==0)
    {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
        return;
    }

    Node *temp = head;
    int i = 0;
    while (temp && i < pos - 1)
    {
        temp = temp->next;
        i++;
    }

    if (temp == NULL)
    {
        printf("Position not found\n");
        free(newNode);
        return;
    }

    // Insert in middle or end
    newNode->next = temp->next;
    newNode->prev = temp;
    if (temp->next != NULL)
        temp->next->prev = newNode;
    else
        tail = newNode; // update tail if inserted at the end
    temp->next = newNode;
}


void deleteAtPosition(int pos)
{
    if(head==NULL || pos<1)
    {
        printf("Invalid operation.\n");
        return;
    }

    Node* temp=head;

    if(pos==1)
    {
        head=head->next;
        if(head)
            head->prev = NULL;
        else tail=NULL;

        printf("Deleted: %d\n", temp->data);
        free(temp);
        return;
    }

    for(int i=1; i<pos && temp; i++)
        temp=temp->next;

    if(temp==NULL)
    {
        printf("Position out of range.\n");
        return;
    }

    if(temp->prev)
        temp->prev->next=temp->next;

    if(temp->next)
        temp->next->prev=temp->prev;

    if(temp==tail)
        tail=temp->prev;

    printf("Deleted: %d\n", temp->data);
    free(temp);
}

void insertAfterValue(int key, int data)
{
    Node* temp=head;

    while(temp && temp->data != key)
        temp=temp->next;

    if(temp==NULL)
    {
        printf("Element %d not found.\n", key);
        return;
    }

    Node* newNode=createNode(data);
    newNode->next=temp->next;
    newNode->prev=temp;

    if(temp->next)
        temp->next->prev=newNode;

    temp->next=newNode;

    if(temp==tail)
        tail=newNode;
}

void insertBeforeValue(int key, int data)
{
    Node* temp=head;

    while(temp && temp->data != key)
        temp=temp->next;

    if(temp==NULL)
    {
        printf("Element %d not found.\n", key);
        return;
    }

    Node* newNode=createNode(data);
    newNode->next=temp;
    newNode->prev=temp->prev;

    if(temp->prev)
        temp->prev->next=newNode;

    else
        head=newNode;

    temp->prev=newNode;
}

void traverseForward()
{
    Node* temp=head;

    if(!temp)
    {
        printf("List is empty.\n");
        return;
    }

    printf("List (forward): ");

    while(temp)
    {
        printf("%d ", temp->data);
        temp=temp->next;
    }
    printf("\n");
}

void traverseReverse()
{
    Node* temp=tail;

    if(!temp)
    {
        printf("List is empty.\n");
        return;
    }

    printf("List (reverse): ");

    while(temp)
    {
        printf("%d ", temp->data);
        temp=temp->prev;
    }
    printf("\n");
}

int main()
{
    int choice, data, pos, key;

    while(1)
    {
        printf("\n------ Menu ------\n");
        printf("0. Insert at rear\n");
        printf("1. Delete from rear\n");
        printf("2. Insert at position\n");
        printf("3. Delete at position\n");
        printf("4. Insert after value\n");
        printf("5. Insert before value\n");
        printf("6. Traverse forward\n");
        printf("7. Traverse reverse\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 0:
                printf("Enter element to insert at rear: ");
                scanf("%d", &data);
                insertAtRear(data);
                break;

            case 1:
                deleteAtRear();
                break;

            case 2:
                printf("Enter position: ");
                scanf("%d", &pos);
                printf("Enter element: ");
                scanf("%d", &data);
                insertAtPosition(pos, data);
                break;

            case 3:
                printf("Enter position: ");
                scanf("%d", &pos);
                deleteAtPosition(pos);
                break;

            case 4:
                printf("Enter key: ");
                scanf("%d", &key);
                printf("Enter element to insert after %d: ", key);
                scanf("%d", &data);
                insertAfterValue(key, data);
                break;

            case 5:
                printf("Enter key: ");
                scanf("%d", &key);
                printf("Enter element to insert before %d: ", key);
                scanf("%d", &data);
                insertBeforeValue(key, data);
                break;

            case 6:
                traverseForward();
                break;

            case 7:
                traverseReverse();
                break;

            case 8:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
