//Roll no:<2510110355>
//Name : <Ranbir Dalip Singh>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int roll[20], age[20], mark[20];
    int i, j, count, printed[20] = {0};
    srand(time(0));

    for (i = 0; i < 20; i++)
    {
        roll[i] = (rand() % 1001) + 1000;
        age[i] = (rand() % 11) + 15;
        mark[i] = rand() % 101;
    }

    printf("All Students Data:\n");
    for (i = 0; i < 20; i++)
    {
        printf("Roll: %d  Age: %d  Mark: %d\n", roll[i], age[i], mark[i]);
    }

    printf("\nStudents having identical marks:\n");
    int found = 0;

    for (i = 0; i < 20; i++)
    {
        if (printed[i])
            continue;
        count = 0;
        for (j = 0; j < 20; j++)
        {
            if (mark[i] == mark[j])
                count++;
        }
        if (count > 1)
        {
            found = 1;
            printf("\n--- Students with Mark = %d ---\n", mark[i]);
            for (j = 0; j < 20; j++)
            {
                if (mark[j] == mark[i])
                {
                    printf("Roll: %d  Age: %d  Mark: %d\n", roll[j], age[j], mark[j]);
                    printed[j] = 1;
                }
            }
        }
    }

    if (!found)
        printf("\nNo students have identical marks.\n");

    return 0;
}
