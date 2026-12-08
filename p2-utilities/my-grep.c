/* my-grep.c
 * Etsii hakusanan sisältävät rivit.
 * Tekijä: Otto Nevala
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void etsi(FILE *f, char *sana) {
    char *rivi = NULL;
    size_t koko = 0;

    while (getline(&rivi, &koko, f) != -1) {
        // tulostetaan vain osumat
        if (strstr(rivi, sana) != NULL) {
            printf("%s", rivi);
        }
    }

    free(rivi);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }

    // ei tiedostoja → luetaan stdin
    if (argc == 2) {
        etsi(stdin, argv[1]);
        return 0;
    }

    for (int i = 2; i < argc; i++) {
        FILE *f = fopen(argv[i], "r");
        if (f == NULL) {
            printf("my-grep: cannot open file\n");
            exit(1);
        }

        etsi(f, argv[1]);
        fclose(f);
    }

    return 0;
}
