/* my-zip.c
 * Yksinkertainen run-length encoding -pakkaus.
 * Tekijä: Otto Nevala
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    int edellinen = EOF;
    int maara = 0;
    int c;

    for (int i = 1; i < argc; i++) {
        FILE *f = fopen(argv[i], "r");
        if (f == NULL) {
            printf("my-zip: cannot open file\n");
            exit(1);
        }

        // pakataan merkki kerrallaan
        while ((c = fgetc(f)) != EOF) {
            if (edellinen == EOF) {
                edellinen = c;
                maara = 1;
            } else if (c == edellinen) {
                maara++;
            } else {
                char merkki = edellinen;
                fwrite(&maara, sizeof(int), 1, stdout);
                fwrite(&merkki, sizeof(char), 1, stdout);

                edellinen = c;
                maara = 1;
            }
        }

        fclose(f);
    }

    // viimeinen pätkä vielä ulos
    if (maara > 0) {
        char merkki = edellinen;
        fwrite(&maara, sizeof(int), 1, stdout);
        fwrite(&merkki, sizeof(char), 1, stdout);
    }

    return 0;
}
