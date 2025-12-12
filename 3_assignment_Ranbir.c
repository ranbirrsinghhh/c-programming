#include <stdio.h>
#include <string.h>
#include <ctype.h>

void conv(char str[]);
void anagram();
void change();

int main() {
    char str[100];

    printf("Enter a line of text: ");
    gets(str);

    printf("\nYou entered: %s\n", str);

    conv(str);
    anagram();
    change();

    return 0;
}

void conv(char str[]) {
    int i;
    printf("\nString with uppercase letters converted to lowercase:\n");
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z')
            str[i] = str[i] + 32;
    }
    printf("%s\n", str);
}

void anagram() {
    char word1[50], word2[50];
    int len1, len2, i, j, found;

    printf("\nEnter first word to check for anagram: ");
    scanf("%s", word1);

    printf("Enter second word: ");
    scanf("%s", word2);

    len1 = strlen(word1);
    len2 = strlen(word2);

    if (len1 != len2) {
        printf("Not an anagram.\n");
        return;
    }

    for (i = 0; i < len1; i++) {
        found = 0;
        for (j = 0; j < len2; j++) {
            if (word1[i] == word2[j]) {
                word2[j] = '0';
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("Not an anagram.\n");
            return;
        }
    }

    printf("The words are anagrams.\n");
}

void change() {
    char noun[50];

    printf("\nEnter a noun to change to plural: ");
    scanf("%s", noun);

    int len = strlen(noun);

    if (noun[len - 1] == 'y') {
        noun[len - 1] = '\0';
        strcat(noun, "ies");
    } else if (noun[len - 1] == 's') {
        strcat(noun, "es");
    } else {
        strcat(noun, "s");
    }

    printf("Plural form: %s\n", noun);
}
