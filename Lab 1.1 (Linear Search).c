#include<stdio.h>
// Q1. Given an array of n integers and a key element, write a C program to search the element using linear search.

int main()
{
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n], key;

    printf("Enter %d elements:\n", n);
    for(int i=0; i<n; i++)
        scanf("%d", &arr[i]);

    printf("Enter key to search: ");
    scanf("%d", &key);

    for(int i=0; i<n; i++)
    {
        if(arr[i]==key)
        {
            printf("Key found at pos %d.", (i+1));
            return 0;
        }
    }

    printf("Key not found.");
    return 0;
}
