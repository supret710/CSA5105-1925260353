#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define M 26

/* Reduce x into the range 0..25, even if x is negative */
static int mod26(int x)
{
    return (x % M + M) % M;
}

/* Multiplicative inverse of a mod 26, or -1 if none exists */
static int inverse(int a)
{
    for (int i = 1; i < M; i++)
        if (mod26(a) * i % M == 1)
            return i;
    return -1;
}

/* C = (a*p + b) mod 26 */
static void encrypt(char *s, int a, int b)
{
    for (; *s; s++) {
        unsigned char c = (unsigned char)*s;
        if (isalpha(c)) {
            int base = isupper(c) ? 'A' : 'a';
            *s = (char)(base + mod26(a * (c - base) + b));
        }
    }
}

/* p = a_inv * (C - b) mod 26 */
static void decrypt(char *s, int a_inv, int b)
{
    for (; *s; s++) {
        unsigned char c = (unsigned char)*s;
        if (isalpha(c)) {
            int base = isupper(c) ? 'A' : 'a';
            *s = (char)(base + mod26(a_inv * (c - base - b)));
        }
    }
}

int main(void)
{
    char text[1024];
    int a, b;

    printf("Enter plaintext: ");
    if (!fgets(text, sizeof text, stdin))
        return 1;
    text[strcspn(text, "\n")] = '\0';

    printf("Enter keys a and b: ");
    if (scanf("%d %d", &a, &b) != 2) {
        fprintf(stderr, "Invalid input.\n");
        return 1;
    }

    /* Reduce first to avoid overflow with large keys */
    a = mod26(a);
    b = mod26(b);

    int a_inv = inverse(a);
    if (a_inv == -1) {
        fprintf(stderr, "Invalid key: a must be coprime with 26.\n");
        fprintf(stderr, "Valid values (mod 26): 1 3 5 7 9 11 15 17 19 21 23 25\n");
        return 1;
    }

    encrypt(text, a, b);
    printf("Ciphertext: %s\n", text);

    decrypt(text, a_inv, b);
    printf("Decrypted:  %s\n", text);
    return 0;
}
