#include <stdio.h>
#include <string.h>

int main()
{
    char str[21];
    int len, i, temp;

    printf("Enter a string (max 20 characters): ");
    scanf("%s", str);

    len = strlen(str);

    for (i = len - 1; i > 0; i -= 2)
    {
        temp = str[i];
        str[i] = str[i - 1];
        str[i - 1] = temp;
    }

    printf("String after pairwise exchange: %s\n", str);

    return 0;
}
