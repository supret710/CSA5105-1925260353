#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Build the cipher alphabet: keyword letters first (no repeats),
   then the unused letters in normal order. */
void build_cipher(const char *keyword, char cipher[27])
{
    int used[26] = {0}, n = 0;

    for (int i = 0; keyword[i] != '\0'; i++) {
        if (isalpha((unsigned char)keyword[i])) {
            int c = toupper((unsigned char)keyword[i]) - 'A';
            if (!used[c]) {
                used[c] = 1;
                cipher[n++] = 'A' + c;
            }
        }
    }
    for (int c = 0; c < 26; c++)
        if (!used[c])
            cipher[n++] = 'A' + c;

    cipher[26] = '\0';
}

void encrypt(char *text, const char cipher[27])
{
    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char ch = text[i];
        if (isupper(ch))
            text[i] = cipher[ch - 'A'];
        else if (islower(ch))
            text[i] = tolower((unsigned char)cipher[ch - 'a']);
    }
}

void decrypt(char *text, const char cipher[27])
{
    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char ch = text[i];
        if (isalpha(ch)) {
            int pos = strchr(cipher, toupper(ch)) - cipher;
            text[i] = isupper(ch) ? 'A' + pos : 'a' + pos;
        }
    }
}

int main(void)
{
    char keyword[100], message[1000], cipher[27];

    printf("Enter keyword: ");
    if (!fgets(keyword, sizeof keyword, stdin)) return 1;

    printf("Enter message: ");
    if (!fgets(message, sizeof message, stdin)) return 1;
    message[strcspn(message, "\n")] = '\0';

    build_cipher(keyword, cipher);

    printf("\nPlain : ABCDEFGHIJKLMNOPQRSTUVWXYZ\n");
    printf("Cipher: %s\n", cipher);

    encrypt(message, cipher);
    printf("\nEncrypted: %s\n", message);

    decrypt(message, cipher);
    printf("Decrypted: %s\n", message);

    return 0;
}
