#include <stdio.h>

int main()
{
    int n;
    int i, j, k;
    int stars, spaces;

    printf("Enter numeber of rows (Less than 20) \n");
    scanf("%d", &n);

    stars = 1;
    spaces = n / 2;

    for (i = 1; i <= n; i++)
    {
        for (j = 1; j <= spaces; j++)
        {
            printf(" ");
        }

        for (k = 1; k <= stars; k++)
        {
            printf("*");
        }

        printf("\n");
        stars = stars + 2;
        spaces = spaces - 1;
    }

    return 0;
}