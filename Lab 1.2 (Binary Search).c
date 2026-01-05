#include<stdio.h>
// Q2. Given an array of integers, implement binary search to find the position of a given key.

int main()
{
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n], key;

    printf("Enter %d elements in ascending order:\n", n);
    for(int i=0; i<n; i++)
        scanf("%d", &arr[i]);

    printf("Enter key to search: ");
    scanf("%d", &key);

   int low=0, high=n-1;

   while(high>low)
   {
        int mid=(low+high)/2;

        if(arr[mid]==key)
        {
            printf("Key found at pos %d", (mid+1));
            return 0;
        }

        else if(arr[mid]>key)
            high=mid-1;

        else
            low=mid+1;
   }

   printf("Key not found");
   return 0;
}
