    #include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node* next;
    struct Node* prev;
};

struct Node* createNode(int data)
{
    struct Node* newNode=(struct Node*)malloc(sizeof(struct Node));
    newNode->data=data;
    newNode->next=NULL;
    newNode->prev=NULL;
    return newNode;
}

struct Node* concatenate(struct Node* X1, struct Node* X2)
{
    if (X1==NULL)
        return X2;

    if (X2==NULL)
        return X1;

    struct Node* temp=X1;

    while (temp->next!=NULL)
        temp=temp->next;

    temp->next=X2;
    X2->prev=temp;

    return X1;
}

void printList(struct Node* head)
{
    struct Node* temp=head;

    while (temp!=NULL)
    {
        printf("%d ", temp->data);
        temp=temp->next;
    }

    printf("\n");
}

int main()
{

    struct Node* X1=createNode(1);
    X1->next=createNode(2);
    X1->next->prev=X1;
    X1->next->next=createNode(3);
    X1->next->next->prev=X1->next;

    struct Node* X2=createNode(4);
    X2->next=createNode(5);
    X2->next->prev=X2;

    printf("X1 before concatenation: ");
    printList(X1);
    printf("X2 before concatenation: ");
    printList(X2);

    X1=concatenate(X1, X2);

    printf("After concatenation (X1): ");
    printList(X1);

    return 0;
}

