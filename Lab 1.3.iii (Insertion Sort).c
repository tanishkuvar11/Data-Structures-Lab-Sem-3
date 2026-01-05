#include<stdio.h>
// Q3.iii. Insertion Sort

int main()
{
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n], key;

    printf("Enter %d elements:\n", n);
    for(int i=0; i<n; i++)
        scanf("%d", &arr[i]);

   for (int i=1; i<n; i++)
    {
        key=arr[i];
        int j=i-1;

        while(j>=0 && arr[j]>key)
        {
            arr[j+1]=arr[j];
            j-=1;
        }

        arr[j+1]=key;
    }

    printf("Sorted array: \n");
    for(int i=0; i<n; i++)
        printf("%d ", arr[i]);

    return 0;
}
