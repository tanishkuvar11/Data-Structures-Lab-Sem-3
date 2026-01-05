    // Q1) Write a small function to find the smallest element in an array using pointers.

#include <stdio.h>
#include <stdlib.h>

int smallest(int *arr, int n)
{
    int min=*arr;

    for(int i=1; i<n; i++)
    {
        if(*(arr+i)<min)
            min=*(arr+i);
    }
    return min;
}

int main()
{
    int n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int *arr=(int*)malloc(n*sizeof(int));

    printf("\nEnter %d elements:\n", n);
    for(int i=0; i<n; i++)
        scanf("%d", arr+i);
    printf("\nSmallest element: %d\n", smallest(arr, n));

    free(arr);

    return 0;
}
