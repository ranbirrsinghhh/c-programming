//Roll no:<2510110355>
//Name : <Ranbir Dalip Singh>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int arr[100];
    int freq[11] = {0};
    int i, num, maxFreq = 0;

    srand(time(0));

    printf("Original Array:\n");
    for (i = 0; i < 100; i++)
    {
        arr[i] = (rand() % 11) + 10;
        printf("%d ", arr[i]);
        if ((i + 1) % 10 == 0)
            printf("\n");
    }

    for (i = 0; i < 100; i++)
    {
        num = arr[i];
        freq[num - 10]++;
    }

    printf("\nNumber\tFrequency\n");
    printf("-----------------\n");
    for (i = 0; i < 11; i++)
    {
        if (freq[i] > 0)
        {
            printf("%d\t%d\n", i + 10, freq[i]);
        }
        if (freq[i] > maxFreq)
            maxFreq = freq[i];
    }

    printf("\nNumber(s) with highest frequency (%d):\n", maxFreq);
    for (i = 0; i < 11; i++)
    {
        if (freq[i] == maxFreq)
        {
            printf("%d ", i + 10);
        }
    }
    printf("\n");

    return 0;
}
