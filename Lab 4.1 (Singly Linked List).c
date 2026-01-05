#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node* next;
} Node;

Node* head=NULL;

Node* createNode(int data)
{
    Node* newNode=(Node*)malloc(sizeof(Node));
    newNode->data=data;
    newNode->next=NULL;
    return newNode;
}

void insertAtBeginning(int data)
{
    Node* newNode=createNode(data);

    if(head==NULL)
    {
        head=newNode;
        return;
    }

    newNode->next=head->next;
    head=newNode;
}

void insertAtEnd(int data)
{
    Node* newNode=createNode(data);

    if(head==NULL)
    {
        head=newNode;
        return;
    }

    Node* temp=head;
    while((temp->next)!=NULL)
        temp=temp->next;
    temp->next=newNode;
}

void insertBefore(int data, int target)
{
    Node* newNode=createNode(data);

    if(head==NULL)
    {
        printf("List is empty.\n");
        return;
    }

    if((head->data)==target)
    {
        insertAtBeginning(data);
        return;
    }

    Node* temp=head;
    while((temp->next)&&(temp->next->data)!=target)
        temp = temp->next;

    if((temp->next)==NULL)
    {
        printf("Element %d not found.\n", target);
        free(newNode);
    }

    else
    {
        newNode->next=temp->next;
        temp->next=newNode;
    }
}

void insertAfter(int data, int target)
{
    Node* temp=head;
    while(temp&&temp->data!=target)
        temp=temp->next;

    if(temp==NULL)
    {

        printf("Element %d not found.\n", target);
        return;
    }

    Node* newNode = createNode(data);
    newNode->next = temp->next;
    temp->next = newNode;
}

void insertAtPos(int data, int pos)
{
    if(head==NULL)
    {
        printf("Empty.\n");
        return;
    }

    Node* newNode = createNode(data);
    Node *temp=head;
    int i=0;

    if(pos == 0)    
    {
    insertAtBeginning(data);
    return;
    }

    while(temp && i<pos-1)
    {
        temp=temp->next;
        i++;
    }

    if(!temp)
    {
        printf("Invalid pos.\n");
        free(newNode);
        return;
    }

    newNode->next=temp->next;
    temp->next=newNode;
}

void deleteNode(int target)
{
    if(head==NULL)
    {

        printf("List is empty.\n");
        return;
    }

    if((head->data)==target)
    {
        Node* temp=head;
        head=head->next;
        free(temp);
        return;
    }

    Node* temp = head;

    while((temp->next)&&(temp->next->data)!=target)
        temp=temp->next;

    if((temp->next)==NULL)
        printf("Element %d not found.\n", target);

    else
    {
        Node* toDelete=temp->next;
        temp->next=toDelete->next;
        free(toDelete);
    }
}

void traverse()
{
    Node* temp=head;
    if(!temp)
    {
        printf("List is empty.\n");
        return;
    }

    printf("Linked List: ");

    while(temp)
    {
        printf("%d ", temp->data);
        temp=temp->next;
    }
    printf("\n");
}

void reverseList()
{
    Node *prev=NULL;
    Node *current=head;
    Node *next=NULL;

    while(current)
    {
        next=current->next;
        current->next=prev;
        prev=current;
        current=next;
    }

    head=prev;
}

void sortList()
{
    if((!head)||(!head->next))
        return;

    int swapped;
    Node *ptr1, *lptr=NULL;

    do
    {
        swapped = 0;
        ptr1=head;

        while((ptr1->next)!=lptr)
        {
            if((ptr1->data)>(ptr1->next->data))
            {
                int temp=ptr1->data;
                ptr1->data=ptr1->next->data;
                ptr1->next->data=temp;
                swapped=1;
            }
            ptr1=ptr1->next;
        }

        lptr = ptr1;
    } while(swapped);
}

void deleteAlternate()
{
    if(!head)
        return;

    Node* prev=head;
    Node* current=head->next;

    while(prev&&current)
    {
        prev->next=current->next;
        free(current);
        prev=prev->next;

        if(prev)
            current=prev->next;
    }
}

void insertSorted(int data)
{
    Node* newNode=createNode(data);

    if (((!head)||data)<(head->data))
    {
        newNode->next=head;
        head=newNode;
        return;
    }

    Node* temp=head;

    while(((temp->next)&&(temp->next->data))<data)
        temp = temp->next;

    newNode->next=temp->next;
    temp->next=newNode;
}

int main()
{
    int choice, data, target;

    while(1)
    {
        printf("\n------ Menu ------\n");
        printf("0. Insert at end (initialize list)\n");
        printf("1. Insert before element\n");
        printf("2. Insert after element\n");
        printf("3. Delete element\n");
        printf("4. Traverse list\n");
        printf("5. Reverse list\n");
        printf("6. Sort list\n");
        printf("7. Delete alternate nodes\n");
        printf("8. Insert into sorted list\n");
        printf("9. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 0:
                printf("Enter element to insert at end: ");
                scanf("%d", &data);
                insertAtEnd(data);
                break;

            case 1:
                printf("Enter element to insert: ");
                scanf("%d", &data);
                printf("Insert before which element? ");
                scanf("%d", &target);
                insertBefore(data, target);
                break;

            case 2:
                printf("Enter element to insert: ");
                scanf("%d", &data);
                printf("Insert after which element? ");
                scanf("%d", &target);
                insertAfter(data, target);
                break;

            case 3:
                printf("Enter element to delete: ");
                scanf("%d", &target);
                deleteNode(target);
                break;

            case 4:
                traverse();
                break;

            case 5:
                reverseList();
                printf("List reversed.\n");
                break;

            case 6:
                sortList();
                printf("List sorted in ascending order.\n");
                break;

            case 7:
                deleteAlternate();
                printf("Alternate nodes deleted.\n");
                break;

            case 8:
                printf("Enter element to insert into sorted list: ");
                scanf("%d", &data);
                insertSorted(data);
                break;

            case 9:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
