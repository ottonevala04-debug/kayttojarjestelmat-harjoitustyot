/* my-cat.c
 * Tulostaa annettujen tiedostojen sisällön.
 * Yksinkertainen versio catista.
 * Tekijä: Otto Nevala
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    for (int i = 1; i < argc; i++) {
        FILE *f = fopen(argv[i], "r");
        if (f == NULL) {
            printf("my-cat: cannot open file\n");
            exit(1);
        }

        char puskuri[100];

        // luetaan 100 merkkiä kerrallaan
        while (fgets(puskuri, 100, f) != NULL) {
            printf("%s", puskuri);
        }

        fclose(f);
    }

    return 0;
}
