//Roll no:<2510110355>
//Name : <Ranbir Dalip Singh>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int roll[20], age[20], mark[20];
    int i, j, temp;

    srand(time(0));

    for (i = 0; i < 20; i++)
    {
        roll[i] = (rand() % 1001) + 1000;
        age[i] = (rand() % 11) + 15;
        mark[i] = rand() % 101;
    }

    for (i = 0; i < 19; i++)
    {
        for (j = 0; j < 19 - i; j++)
        {
            if (age[j] > age[j + 1])
            {

                temp = age[j];
                age[j] = age[j + 1];
                age[j + 1] = temp;

                temp = roll[j];
                roll[j] = roll[j + 1];
                roll[j + 1] = temp;

                temp = mark[j];
                mark[j] = mark[j + 1];
                mark[j + 1] = temp;
            }
        }
    }

    printf("Students having same ages (in increasing order of age):\n\n");
    for (i = 0; i < 20; i++)
    {
        printf("Roll: %d  Age: %d  Mark: %d\n", roll[i], age[i], mark[i]);
    }

    return 0;
}
