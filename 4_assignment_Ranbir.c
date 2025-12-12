#include <stdio.h>

int main()
{
    char str1[9], str2[4], str3[6];
    char newStr[50];
    int i, j, k, m, n, p, found;

    printf("Enter first string (max 8 characters): ");
    scanf("%s", str1);

    printf("Enter second string (max 3 characters): ");
    scanf("%s", str2);

    printf("Enter third string (max 5 characters): ");
    scanf("%s", str3);

    printf("\nYou entered:\nstr1 = %s\nstr2 = %s\nstr3 = %s\n", str1, str2, str3);

    for (i = 0; str1[i] != '\0'; i++)
        ;
    int len1 = i;

    for (i = 0; str2[i] != '\0'; i++)
        ;
    int len2 = i;

    for (i = 0; str3[i] != '\0'; i++)
        ;
    int len3 = i;

    printf("\nOccurrences of \"%s\" in \"%s\" are at positions: ", str2, str1);
    found = 0;
    for (i = 0; i <= len1 - len2; i++)
    {
        for (j = 0; j < len2; j++)
        {
            if (str1[i + j] != str2[j])
                break;
        }
        if (j == len2)
        {
            printf("%d ", i + 1);
            found = 1;
        }
    }
    if (!found)
        printf("None");

    k = 0;
    i = 0;

    while (i < len1)
    {
        for (j = 0; j < len2; j++)
        {
            if (str1[i + j] != str2[j])
                break;
        }

        if (j == len2)
        {
            for (m = 0; m < len3; m++)
            {
                newStr[k] = str3[m];
                k++;
            }
            i += len2;
        }
        else
        {
            newStr[k] = str1[i];
            k++;
            i++;
        }
    }

    newStr[k] = '\0';

    printf("\nNew string after replacement: %s\n", newStr);

    return 0;
}
