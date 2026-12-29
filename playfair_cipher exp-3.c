#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1024

/* Keeps letters only, converts to upper case and turns J into I. */
void clean(const char *in, char *out)
{
    for (; *in != '\0'; in++) {
        if (isalpha((unsigned char)*in)) {
            char c = (char)toupper((unsigned char)*in);
            *out++ = (c == 'J') ? 'I' : c;
        }
    }
    *out = '\0';
}

/* Fills the 5x5 matrix with the keyword letters (no repeats),
 * followed by the rest of the alphabet (J is left out). */
void build_matrix(const char *keyword, char m[5][5])
{
    char seq[MAX + 27];
    int used[26] = {0};
    int n = 0;

    snprintf(seq, sizeof seq, "%sABCDEFGHIKLMNOPQRSTUVWXYZ", keyword);

    for (int i = 0; seq[i] != '\0' && n < 25; i++) {
        int c = seq[i] - 'A';
        if (!used[c]) {
            used[c] = 1;
            m[n / 5][n % 5] = seq[i];
            n++;
        }
    }
}

/* Splits the plaintext into pairs. A filler is inserted between
 * repeated letters in a pair and after a single last letter.
 * The filler is X, or Q if the letter itself is X. */
void make_pairs(const char *in, char *out)
{
    while (*in != '\0') {
        char a = *in++;
        char b;

        if (*in != '\0' && *in != a)
            b = *in++;
        else
            b = (a == 'X') ? 'Q' : 'X';

        *out++ = a;
        *out++ = b;
    }
    *out = '\0';
}

void find(char m[5][5], char c, int *row, int *col)
{
    for (int r = 0; r < 5; r++)
        for (int k = 0; k < 5; k++)
            if (m[r][k] == c) {
                *row = r;
                *col = k;
                return;
            }
}

/* shift = 1 encrypts, shift = 4 decrypts (same as -1 mod 5). */
void playfair(char *text, char m[5][5], int shift)
{
    for (size_t i = 0; text[i] != '\0' && text[i + 1] != '\0'; i += 2) {
        int r1 = 0, c1 = 0, r2 = 0, c2 = 0;

        find(m, text[i], &r1, &c1);
        find(m, text[i + 1], &r2, &c2);

        if (r1 == r2) {                 /* same row */
            text[i]     = m[r1][(c1 + shift) % 5];
            text[i + 1] = m[r2][(c2 + shift) % 5];
        } else if (c1 == c2) {          /* same column */
            text[i]     = m[(r1 + shift) % 5][c1];
            text[i + 1] = m[(r2 + shift) % 5][c2];
        } else {                        /* rectangle: swap columns */
            text[i]     = m[r1][c2];
            text[i + 1] = m[r2][c1];
        }
    }
}

int main(void)
{
    char line[MAX];
    char keyword[MAX];
    char plain[MAX];
    char text[2 * MAX];
    char m[5][5];

    printf("Enter the keyword: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the keyword.\n");
        return EXIT_FAILURE;
    }
    clean(line, keyword);

    printf("Enter the plaintext: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the plaintext.\n");
        return EXIT_FAILURE;
    }
    clean(line, plain);

    build_matrix(keyword, m);

    printf("\nPlayfair matrix:\n");
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++)
            printf("%c ", m[r][c]);
        printf("\n");
    }

    make_pairs(plain, text);
    printf("\nPrepared text : %s\n", text);

    playfair(text, m, 1);
    printf("Encrypted text: %s\n", text);

    playfair(text, m, 4);
    printf("Decrypted text: %s\n", text);

    return EXIT_SUCCESS;
}
