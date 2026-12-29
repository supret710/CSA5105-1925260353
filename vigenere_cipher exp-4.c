#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1024

/* Each key letter selects one of 26 shifted alphabets (A = 0 ... Z = 25).
 * The key repeats as needed and advances only when a letter is processed.
 * Case is kept; other characters are left unchanged.
 * decrypt = 0 encrypts, decrypt = 1 decrypts. */
void vigenere(char *text, const char *key, int decrypt)
{
    size_t keylen = strlen(key);
    size_t j = 0;

    for (; *text != '\0'; text++) {
        char base;

        if (*text >= 'A' && *text <= 'Z')
            base = 'A';
        else if (*text >= 'a' && *text <= 'z')
            base = 'a';
        else
            continue;

        int shift = toupper((unsigned char)key[j % keylen]) - 'A';
        if (decrypt)
            shift = 26 - shift;

        *text = (char)(base + (*text - base + shift) % 26);
        j++;
    }
}

/* A valid key is non-empty and contains only letters. */
int valid_key(const char *key)
{
    if (*key == '\0')
        return 0;
    for (; *key != '\0'; key++)
        if (!isalpha((unsigned char)*key))
            return 0;
    return 1;
}

int main(void)
{
    char key[MAX];
    char text[MAX];

    printf("Enter the key (letters only): ");
    if (fgets(key, sizeof key, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the key.\n");
        return EXIT_FAILURE;
    }
    key[strcspn(key, "\n")] = '\0';

    if (!valid_key(key)) {
        fprintf(stderr, "Error: the key must contain letters only.\n");
        return EXIT_FAILURE;
    }

    printf("Enter the plaintext: ");
    if (fgets(text, sizeof text, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the text.\n");
        return EXIT_FAILURE;
    }
    text[strcspn(text, "\n")] = '\0';

    vigenere(text, key, 0);
    printf("Encrypted text: %s\n", text);

    vigenere(text, key, 1);
    printf("Decrypted text: %s\n", text);

    return EXIT_SUCCESS;
}
