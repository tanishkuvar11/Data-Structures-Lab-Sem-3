// Q2) Write a recursive C program to implement Selection Sort using pointers.

#include<stdio.h>
#include<stdlib.h>

int findMinIndex(int* arr, int n, int start)
{
    if(start==n-1)
        return start;

    int minIndex=findMinIndex(arr, n, start+1);

    if(*(arr+start)<*(arr+minIndex))
        return start;
    else
        return minIndex;
}

void recursiveSelectionSort(int* arr, int n, int start)
{
    if(start==n-1)
        return;

    int minIndex=findMinIndex(arr, n, start);

    if(minIndex!=start)
    {
        int temp=*(arr+start);
        *(arr+start)=*(arr+minIndex);
        *(arr+minIndex)=temp;
    }
    recursiveSelectionSort(arr, n, start+1);
}

int main()
{
    int n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int* arr=(int*)malloc(n*sizeof(int));

    printf("\nEnter %d elements:\n", n);
    for(int i=0; i<n; i++)
        scanf("%d", arr+i);

    recursiveSelectionSort(arr, n, 0);

    printf("\nSorted array:\n");
    for(int i=0; i<n; i++)
        printf("%d ", *(arr+i));
    printf("\n");

    free(arr);

    return 0;
}
