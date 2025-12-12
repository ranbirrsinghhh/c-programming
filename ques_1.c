#include <stdio.h>

int main()
{
    int n;
    int age;
    int i;
    int max, min;
    float sum = 0, avg;

    printf("Enter the number of patients :\n");
    scanf("%d", &n);

    printf("Enter age of patients 1 :\n");
    scanf("%d", &age);

    sum = age;
    max = age;
    min = age;

    for (i = 2; i <= n; i++)
    {
        printf("Enter age of %d\n", i);
        scanf("%d", &age);

        sum = sum + age;

        if (age > max)
            max = age;
        if (age < min)
            min = age;
    }

    avg = sum / n;

    printf("Average age is %.2f \n", avg);
    printf("Maximum age is %d \n ", max);
    printf("Minimum age is %d \n", min);

    return 0;
}