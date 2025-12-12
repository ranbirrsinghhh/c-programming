
#include <stdio.h>
#include <string.h>

int main()
{
    char str1[15], str2[5];
    int len1, len2, i, j, matchCount = 0;

    printf("Enter the first string (less than 15 characters): ");
    scanf("%s", str1);

    printf("Enter the second string (less than 5 characters): ");
    scanf("%s", str2);

    len1 = strlen(str1);
    len2 = strlen(str2);

    printf("\"%s\" matches at Locations ", str2);

    for (i = 0; i <= len1 - len2; i++)
    {
        for (j = 0; j < len2; j++)
        {
            if (str1[i + j] != str2[j])
                break;
        }
        if (j == len2)
        {
            matchCount++;
            printf("%d ", i + 1);
        }
    }

    printf(": %d matches\n", matchCount);

    return 0;
}
