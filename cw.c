#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>

typedef struct {
    size_t chars;
    size_t bytes;
    size_t lines;
    size_t words;
} Counts;

void countFile(FILE *fp, Counts *c) {
    wint_t ch;
    int inWord = 0;
    char mb[MB_CUR_MAX + 1];

    mbstate_t state;

    memset(&state, 0, sizeof(state));

    c->chars = 0;
    c->bytes = 0;
    c->lines = 0;
    c->words = 0;

    while ((ch = fgetwc(fp)) != WEOF) {
        c->chars++;

        memset(&state, 0, sizeof(state));
        int bytes = wcrtomb(mb, ch, &state);

        if (bytes != -1)
            c->bytes += bytes;

        if (ch == L'\n')
            c->lines++;

        if (iswspace(ch)) {
            inWord = 0;
        } else if (!inWord) {
            c->words++;
            inWord = 1;
        }
    }
}

int main(int argc, char *argv[])
{
    FILE *fp = stdin;
    char *option = NULL;
    char *filename = NULL;

    setlocale(LC_ALL, "");

    if (argc == 1) {
        fp = stdin;
    } else if (argc == 2) {
        if (argv[1][0] == '-') {
            option = argv[1];
            fp = stdin;
        }
        else {
            filename = argv[1];

            fp = fopen(filename, "rb");

            if (fp == NULL) {
                perror("fopen");
                return 1;
            }
        }
    } else if (argc == 3) {
        option = argv[1];
        filename = argv[2];

        fp = fopen(filename, "rb");

        if (fp == NULL) {
            perror("fopen");
            return 1;
        }
    }
    else {
        fprintf(stderr,
                "Usage: %s [-c|-l|-w|-m] [file]\n",
                argv[0]);
        return 1;
    }

    Counts c;

    countFile(fp, &c);

    if (option == NULL) {
        if (filename)
            printf("%6zu %6zu %6zu %s\n",
                   c.lines,
                   c.words,
                   c.bytes,
                   filename);
        else
            printf("%7zu %7zu %7zu\n",
                   c.lines,
                   c.words,
                   c.bytes);
    } else if (strcmp(option, "-c") == 0) {
        if (filename)
            printf("%zu %s\n", c.bytes, filename);
        else
            printf("%zu\n", c.bytes);
    } else if (strcmp(option, "-l") == 0) {
        if (filename)
            printf("%zu %s\n", c.lines, filename);
        else
            printf("%zu\n", c.lines);
    } else if (strcmp(option, "-w") == 0) {
        if (filename)
            printf("%zu %s\n", c.words, filename);
        else
            printf("%zu\n", c.words);

    } else if (strcmp(option, "-m") == 0) {
        if (filename)
            printf("%zu %s\n", c.chars, filename);
        else
            printf("%zu\n", c.chars);
    }

    else {
        fprintf(stderr, "Invalid option: %s\n", option);

        if (fp != stdin)
            fclose(fp);

        return 1;
    }


    if (fp != stdin)
        fclose(fp);

    return 0;
}
