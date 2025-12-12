//Roll no:<2510110355>
//Name : <Ranbir Dalip Singh>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int arr[50];
    int n = 50;
    int i;

    srand(time(0));
    for (i = 0; i < n; i++)
    {
        arr[i] = 10 + rand() % 91;
    }

    printf("Array elements:\n");
    for (i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n\n");

    int pos = 0, isize = 1;
    int mpos = 0, msize = 1;
    int found = 0;

    printf("Increasing sequences:\n");
    for (i = 1; i < n; i++)
    {
        if (arr[i] > arr[i - 1])
        {
            isize++;
        }
        else
        {
            if (isize > 1)
            {
                found = 1;
                printf("[ ");
                for (int j = pos; j < pos + isize; j++)
                {
                    printf("%d ", arr[j]);
                }
                printf("]\n");
                if (isize > msize)
                {
                    msize = isize;
                    mpos = pos;
                }
            }
            pos = i;
            isize = 1;
        }
    }

    if (isize > 1)
    {
        found = 1;
        printf("[ ");
        for (int j = pos; j < pos + isize; j++)
        {
            printf("%d ", arr[j]);
        }
        printf("]\n");
        if (isize > msize)
        {
            msize = isize;
            mpos = pos;
        }
    }

    if (found)
    {
        printf("\nLargest increasing sequence:\n[ ");
        for (i = mpos; i < mpos + msize; i++)
        {
            printf("%d ", arr[i]);
        }
        printf("]\n");
    }
    else
    {
        printf("No increasing sequence of numbers present.\n");
    }

    return 0;
}
