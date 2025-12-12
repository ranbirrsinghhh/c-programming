//Roll no:<2510110355>
//Name : <Ranbir Dalip Singh>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int arr[50];
    int i, count = 0;

    srand(time(0));

    for (i = 0; i < 50; i++)
    {
        arr[i] = (rand() % 91) + 10;
    }

    printf("Original array:\n");
    for (i = 0; i < 50; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    for (i = 0; i < 48; i += 4)
    {

        if (arr[i] > arr[i + 2])
        {
            int temp = arr[i];
            arr[i] = arr[i + 2];
            arr[i + 2] = temp;
            count++;
        }
    }

    printf("\nArray after interchanges:\n");
    for (i = 0; i < 50; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n\nTotal number of interchanges = %d\n", count);

    return 0;
}
