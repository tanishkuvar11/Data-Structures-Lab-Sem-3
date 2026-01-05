// Q3) Implement a C program to read, display, and find the product of two matrices using functions with appropriate parameters.

#include<stdio.h>
#include<stdlib.h>

int **allocateMatrix(int r, int c)
{
    int**m=malloc(r*sizeof(int*));

    for(int i=0; i<r; i++)
        m[i]=malloc(c*sizeof(int));
    return m;
}

void readMatrix(int **m, int r, int c)
{
    printf("Enter a %dx%d matrix: \n", r, c);
    for(int i=0; i<r; i++)
        for(int j=0; j<c; j++)
            scanf("%d",*(m+i)+j);
}

void displayMatrix(int **m, int r, int c)
{
    for(int i=0; i<r; i++)
    {
        for(int j=0; j<c; j++)
            printf("%d ", *(*(m+i)+j));
        printf("\n");
    }
}

int **multiply(int **a, int r1, int c1, int **b, int r2, int c2)
{
    if(c1!=r2)
        return NULL;

    int **res=allocateMatrix(r1, c2);

    for(int i=0; i<r1; i++)
    {
        for(int j=0; j<c2; j++)
        {
            *(*(res+i)+j)=0;

            for(int k=0; k<c1; k++)
                *(*(res+i)+j)+=*(*(a+i)+k)*(*(*(b+k)+j));
        }
    }
    return res;
}

void freeMatrix(int **m, int r)
{
    for(int i=0; i<r; i++)
        free(m[i]);
    free(m);
}

int main()
{
    int r1, c1, r2, c2;

    printf("Enter rows and columns of matrix 1:\n");
    scanf("%d %d", &r1, &c1);

    printf("Enter rows and columns of matrix 2:\n");
    scanf("%d %d", &r2, &c2);

    int **a=allocateMatrix(r1, c1);
    int **b=allocateMatrix(r2, c2);

    readMatrix(a, r1, c1);
    printf("\n");
    readMatrix(b, r2, c2);
    printf("\n");

    int **p=multiply(a, r1, c1, b, r2, c2);

    if(p==NULL)
        printf("Cannot multiply\n");

    else
    {
        displayMatrix(p, r1, c2);
        freeMatrix(p, r1);
    }

    freeMatrix(a, r1);
    freeMatrix(b, r2);

    return 0;
}
