#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Shift every letter k places down the alphabet, wrapping from Z to A.
 * Case is kept; digits, spaces and punctuation are left unchanged. */
void caesar(char *text, int k)
{
    for (; *text != '\0'; text++) {
        if (*text >= 'A' && *text <= 'Z')
            *text = (char)('A' + (*text - 'A' + k) % 26);
        else if (*text >= 'a' && *text <= 'z')
            *text = (char)('a' + (*text - 'a' + k) % 26);
    }
}

int main(void)
{
    char text[1024];
    char line[32];
    char *end;
    long k;

    printf("Enter the plaintext: ");
    if (fgets(text, sizeof text, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the text.\n");
        return EXIT_FAILURE;
    }
    text[strcspn(text, "\n")] = '\0';   /* remove trailing newline */

    printf("Enter the key k (1-25): ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the key.\n");
        return EXIT_FAILURE;
    }
    k = strtol(line, &end, 10);
    if (end == line || (*end != '\n' && *end != '\0') || k < 1 || k > 25) {
        fprintf(stderr, "Error: k must be a whole number from 1 to 25.\n");
        return EXIT_FAILURE;
    }

    caesar(text, (int)k);               /* encrypt */
    printf("Encrypted text: %s\n", text);

    caesar(text, 26 - (int)k);          /* decrypt */
    printf("Decrypted text: %s\n", text);

    return EXIT_SUCCESS;
}
