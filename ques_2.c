#include <stdio.h>

int main()
{
    int num;
    int positive = 0;
    int negative = 0;

    while (1)
    {
        printf("Enter an integer (0 to stop) :");
        scanf("%d", &num);

        if (num == 0)
        {
            break;
        }

        else if (num > 0)
        {
            positive = positive + 1;
        }
        else if (num < 0)
        {
            negative = negative + 1;
        }
        printf("Positive number so far :%d \n", positive);
        printf("Negative number so far :%d \n", negative);
    }
    printf("Programme ended. \n");
    printf("Total postitive numbers : %d \n", positive);
    printf("Total negative numbers : %d \n", negative);

    return 0;
}