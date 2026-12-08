/* my-unzip.c
 * Puraa my-zipin tekemän pakkauksen.
 * Tekijä: Otto Nevala
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {
        FILE *f = fopen(argv[i], "r");
        if (f == NULL) {
            printf("my-unzip: cannot open file\n");
            exit(1);
        }

        int maara;
        char merkki;

        // luetaan määrä + merkki
        while (fread(&maara, sizeof(int), 1, f) == 1) {
            fread(&merkki, sizeof(char), 1, f);

            for (int j = 0; j < maara; j++) {
                printf("%c", merkki);
            }
        }

        fclose(f);
    }

    return 0;
}
