/* Decrypts a simple substitution cipher (save this file as UTF-8). */
#include <stdio.h>
#include <string.h>

typedef struct {
    const char *sym;   /* a string, since some symbols are multibyte */
    char plain;
} Map;

/* Key deduced by frequency analysis and word guessing. */
static const Map key[] = {
    {"8", 'e'}, {";", 't'}, {"4", 'h'}, {"‡", 'o'}, {")", 's'},
    {"*", 'n'}, {"5", 'a'}, {"6", 'i'}, {"(", 'r'}, {"†", 'd'},
    {"1", 'f'}, {"0", 'l'}, {"9", 'm'}, {"2", 'b'}, {":", 'y'},
    {"3", 'g'}, {"?", 'u'}, {"¶", 'v'}, {"—", 'c'}, {".", 'p'},
    {"]", 'w'}
};
#define NSYM ((int)(sizeof key / sizeof key[0]))

static const char *cipher =
    "53‡‡†305))6*;4826)4‡.)4‡);806*;48†8¶60))85;;]8*;:‡*8†83"
    "(88)5*†;46(;88*96*?;8)*‡(;485);5*†2:*‡(;4956*2(5*—4)8¶8*"
    ";4069285);)6†8)4‡‡;1(‡9;48081;8:8‡1;48†85;4)485†528806*81"
    "(‡9;48;(88;4(‡?34;48)4‡;161;:188;‡?;";

int main(void)
{
    int text[512];
    int count[NSYM] = {0};
    int n = 0;

    /* Split the ciphertext into symbols. */
    for (const char *p = cipher; *p != '\0' && n < 512; ) {
        int i;
        for (i = 0; i < NSYM; i++)
            if (strncmp(p, key[i].sym, strlen(key[i].sym)) == 0)
                break;
        if (i == NSYM) {
            fprintf(stderr, "Unknown symbol in ciphertext.\n");
            return 1;
        }
        text[n++] = i;
        count[i]++;
        p += strlen(key[i].sym);
    }

    /* Step 1: symbol frequencies, highest first. */
    printf("Step 1 - symbol frequencies (%d symbols):\n", n);
    int done[NSYM] = {0};
    for (int k = 0; k < NSYM; k++) {
        int best = -1;
        for (int i = 0; i < NSYM; i++)
            if (!done[i] && (best < 0 || count[i] > count[best]))
                best = i;
        done[best] = 1;
        printf("  %s : %d\n", key[best].sym, count[best]);
    }

    /* Step 2: the most common 3-symbol group is likely "the". */
    int top = 0, topcount = 0;
    for (int i = 0; i + 2 < n; i++) {
        int c = 0;
        for (int j = 0; j + 2 < n; j++)
            if (text[i] == text[j] && text[i + 1] == text[j + 1] &&
                text[i + 2] == text[j + 2])
                c++;
        if (c > topcount) {
            topcount = c;
            top = i;
        }
    }
    printf("\nStep 2 - most common group: %s%s%s (%d times) = \"the\"\n",
           key[text[top]].sym, key[text[top + 1]].sym,
           key[text[top + 2]].sym, topcount);

    /* Step 3: apply the full key. */
    printf("\nStep 3 - decrypted message:\n");
    for (int i = 0; i < n; i++)
        putchar(key[text[i]].plain);
    putchar('\n');

    return 0;
}
