#include <stdio.h>

void check(char str[]);
void encode1(char str[]);
void encode2(char str[]);

int main()
{
    char str[21];

    printf("Enter a string (max 20 characters): ");
    scanf("%s", str);

    printf("You entered: %s\n", str);

    check(str);
    encode1(str);
    encode2(str);

    return 0;
}

void check(char str[])
{
    int i, count = 0;

    for (i = 0; str[i + 2] != '\0'; i++)
    {
        if (str[i + 2] == str[i] + 1)
        {
            count++;
        }
    }

    printf("Number of times condition is satisfied: %d\n", count);
}

void encode1(char str[])
{
    int i;
    char encoded[21];

    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            encoded[i] = ((str[i] - 'a' + 2) % 26) + 'a';
        }
        else
        {
            encoded[i] = str[i];
        }
    }
    encoded[i] = '\0';

    printf("Encoded string (encode1): %s\n", encoded);
}

void encode2(char str[])
{
    int i, j = 0;
    char encoded[50];

    for (i = 0; str[i] != '\0'; i++)
    {
        encoded[j++] = 'a';
        encoded[j++] = str[i];
    }
    encoded[j] = '\0';

    printf("Encoded string (encode2): %s\n", encoded);
}
