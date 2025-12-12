//Roll no:<2510110355>
//Name : <Ranbir Dalip Singh>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int arr[50];
    int n, i;

    printf("Enter the number of elements (max 50): ");
    scanf("%d", &n);

    if (n > 50 || n <= 0)
    {
        printf("Invalid size! Please enter between 1 and 50.\n");
        return 0;
    }

    srand(time(0));
    for (i = 0; i < n; i++)
    {
        arr[i] = 10 + rand() % 91;
    }

    printf("\nOriginal array:\n");
    for (i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    int mid = n / 2;
    int folded[mid];

    printf("\n\nFolded array:\n");
    for (i = 0; i < mid; i++)
    {
        folded[i] = arr[i] + arr[n - 1 - i];
        printf("%d ", folded[i]);
    }

    printf("\n");

    return 0;
}
