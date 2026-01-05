#include<stdio.h>
// Q3.ii. Selection Sort

int main()
{
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n], temp, min;

    printf("Enter %d elements:\n", n);
    for(int i=0; i<n; i++)
        scanf("%d", &arr[i]);

   for (int i=0; i<n-1; i++)
    {
        min=i;
        for (int j=i+1; j<n; j++)
        {
            if (arr[j] < arr[min])
                min=j;
        }
        temp=arr[min];
        arr[min]=arr[i];
        arr[i]=temp;
    }

    printf("Sorted array: \n");
    for(int i=0; i<n; i++)
        printf("%d ", arr[i]);

    return 0;
}
