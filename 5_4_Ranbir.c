//Roll no:<2510110355>
//Name : <Ranbir Dalip Singh>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int arr[50];
    int i, n, temp;

    srand(time(0));

    printf("Enter number of elements (max 50): ");
    scanf("%d", &n);

    if (n > 50 || n <= 0)
    {
        printf("Invalid size!\n");
        return 0;
    }

    printf("\nOriginal Array:\n");
    for (i = 0; i < n; i++)
    {
        arr[i] = (rand() % 91) + 10;
        printf("%d ", arr[i]);
    }

    int mid = n / 2;
    for (i = 0; i < mid; i++)
    {
        if (n % 2 != 0 && i == mid)
            continue;
        temp = arr[i];
        arr[i] = arr[i + mid + (n % 2)];
        arr[i + mid + (n % 2)] = temp;
    }

    printf("\n\nArray after exchanging halves:\n");
    for (i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
 