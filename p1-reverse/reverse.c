/* reverse.c
 * Kääntää syötteen rivit päinvastaiseen järjestykseen.
 * Käyttää linkitettyä listaa pinona.
 * Tekijä: Otto Nevala
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct solmu {
    char *teksti;
    struct solmu *seuraava;
};

int main(int argc, char *argv[]) {
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    FILE *sisaan = stdin;
    FILE *ulos = stdout;

    // avataan syötetiedosto jos annettu
    if (argc >= 2) {
        sisaan = fopen(argv[1], "r");
        if (sisaan == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }

    if (argc == 3) {
        // sama tiedosto → virhe
        if (strcmp(argv[1], argv[2]) == 0) {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }

        ulos = fopen(argv[2], "w");
        if (ulos == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            if (sisaan != stdin) {
                fclose(sisaan);
            }
            exit(1);
        }
    }

    struct solmu *pino = NULL;
    char *rivi = NULL;
    size_t koko = 0;

    // luetaan rivit pinon päälle (uusin jää ensimmäiseksi)
    while (getline(&rivi, &koko, sisaan) != -1) {
        struct solmu *uusi = malloc(sizeof(struct solmu));
        if (uusi == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }

        uusi->teksti = strdup(rivi);
        if (uusi->teksti == NULL) {
            fprintf(stderr, "malloc failed\n");
            free(uusi);
            exit(1);
        }

        uusi->seuraava = pino;
        pino = uusi;
    }

    // tulostetaan pino (eli käänteisessä järjestyksessä)
    struct solmu *nykyinen = pino;
    while (nykyinen != NULL) {
        fprintf(ulos, "%s", nykyinen->teksti);
        nykyinen = nykyinen->seuraava;
    }

    // vapautetaan muisti
    while (pino != NULL) {
        struct solmu *poistettava = pino;
        pino = pino->seuraava;
        free(poistettava->teksti);
        free(poistettava);
    }

    free(rivi);

    if (sisaan != stdin) {
        fclose(sisaan);
    }
    if (ulos != stdout) {
        fclose(ulos);
    }

    return 0;
}
