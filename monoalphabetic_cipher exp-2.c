#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 26

/* The key lists the ciphertext letters for A, B, C, ... Z in order.
 * Builds both lookup tables. Returns 1 if the key is valid: exactly
 * 26 letters, each used once. Returns 0 otherwise. */
int build_tables(const char *key, char enc[N], char dec[N])
{
    int used[N] = {0};

    if (strlen(key) != N)
        return 0;

    for (int i = 0; i < N; i++) {
        if (!isalpha((unsigned char)key[i]))
            return 0;
        int c = toupper((unsigned char)key[i]) - 'A';
        if (c < 0 || c >= N || used[c])
            return 0;
        used[c] = 1;
        enc[i] = (char)('A' + c);      /* plain  -> cipher */
        dec[c] = (char)('A' + i);      /* cipher -> plain  */
    }
    return 1;
}

/* Replaces each letter using the table. Case is kept; digits,
 * spaces and punctuation are left unchanged. */
void substitute(char *text, const char table[N])
{
    for (; *text != '\0'; text++) {
        if (*text >= 'A' && *text <= 'Z')
            *text = table[*text - 'A'];
        else if (*text >= 'a' && *text <= 'z')
            *text = (char)tolower((unsigned char)table[*text - 'a']);
    }
}

int main(void)
{
    char key[64];
    char text[1024];
    char enc[N], dec[N];

    printf("Enter the key (26 unique letters): ");
    if (fgets(key, sizeof key, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the key.\n");
        return EXIT_FAILURE;
    }
    key[strcspn(key, "\n")] = '\0';

    if (!build_tables(key, enc, dec)) {
        fprintf(stderr, "Error: the key must contain each letter A-Z exactly once.\n");
        return EXIT_FAILURE;
    }

    printf("Enter the plaintext: ");
    if (fgets(text, sizeof text, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the text.\n");
        return EXIT_FAILURE;
    }
    text[strcspn(text, "\n")] = '\0';

    substitute(text, enc);             /* encrypt */
    printf("Encrypted text: %s\n", text);

    substitute(text, dec);             /* decrypt */
    printf("Decrypted text: %s\n", text);

    return EXIT_SUCCESS;
}
