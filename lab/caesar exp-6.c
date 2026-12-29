#include <ctype.h>
#include <stdio.h>

#define M 26

static int mod26(int x)
{
    return (x % M + M) % M;
}

static int inverse(int a)
{
    for (int i = 1; i < M; i++)
        if (a * i % M == 1)
            return i;
    return -1;
}

int main(void)
{
    /* Assumption: ciphertext B stands for E, and U stands for T */
    int p1 = 'E' - 'A', c1 = 'B' - 'A';
    int p2 = 'T' - 'A', c2 = 'U' - 'A';
    int a, b, found = 0;

    /* Search every valid key for one satisfying both equations */
    for (a = 1; a < M && !found; a++) {
        if (inverse(a) == -1)
            continue;
        for (b = 0; b < M; b++) {
            if (mod26(a * p1 + b) == c1 && mod26(a * p2 + b) == c2) {
                found = 1;
                break;
            }
        }
        if (found)
            break;
    }

    if (!found) {
        printf("No valid key found.\n");
        return 1;
    }

    int a_inv = inverse(a);
    printf("Key: a = %d, b = %d\n", a, b);
    printf("Decryption: p = %d(C - %d) mod 26\n", a_inv, b);
    printf("Enter ciphertext: ");

    int ch;
    while ((ch = getchar()) != EOF && ch != '\n') {
        if (isalpha(ch)) {
            int base = isupper(ch) ? 'A' : 'a';
            ch = base + mod26(a_inv * (ch - base - b));
        }
        putchar(ch);
    }
    putchar('\n');
    return 0;
}
