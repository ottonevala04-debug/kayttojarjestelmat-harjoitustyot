/* wish.c
 * Yksinkertainen shell.
 * Tukee pathia, cd:tä, exit:iä, uudelleenohjausta (>) ja rinnakkaisia komentoja (&).
 * Tekijä: Otto Nevala
 */

#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    char error_message[30] = "An error has occurred\n";

    FILE *syote = stdin;

    if (argc > 2) {
        write(STDERR_FILENO, error_message, strlen(error_message));
        exit(1);
    }

    if (argc == 2) {
        syote = fopen(argv[1], "r");
        if (syote == NULL) {
            write(STDERR_FILENO, error_message, strlen(error_message));
            exit(1);
        }
    }

    char *polut[64];
    int polku_n = 1;
    polut[0] = strdup("/bin");   // oletuspolku

    char *rivi = NULL;
    size_t koko = 0;

    while (1) {
        if (argc == 1) {
            printf("wish> ");
            fflush(stdout);
        }

        if (getline(&rivi, &koko, syote) == -1) {
            for (int i = 0; i < polku_n; i++) {
                free(polut[i]);
            }
            free(rivi);
            if (syote != stdin) {
                fclose(syote);
            }
            exit(0);
        }

        char *jaljella = rivi;
        char *osa;
        int lapsia = 0;

        // jaetaan rinnakkaisiin komentoihin (&)
        while ((osa = strsep(&jaljella, "&")) != NULL) {
            char *ulos = NULL;
            char *nuoli = strchr(osa, '>');

            if (nuoli != NULL) {
                *nuoli = '\0';
                ulos = nuoli + 1;
            }

            char *args[64];
            int n = 0;
            char *sana = strtok(osa, " \t\n");

            while (sana != NULL && n < 63) {
                args[n] = sana;
                n++;
                sana = strtok(NULL, " \t\n");
            }
            args[n] = NULL;

            char *tiedosto = NULL;

            if (ulos != NULL) {
                // > ohjaa sekä stdout että stderr
                if (strchr(ulos, '>') != NULL) {
                    write(STDERR_FILENO, error_message, strlen(error_message));
                    continue;
                }

                tiedosto = strtok(ulos, " \t\n");
                char *toinen = strtok(NULL, " \t\n");

                if (tiedosto == NULL || toinen != NULL || n == 0) {
                    write(STDERR_FILENO, error_message, strlen(error_message));
                    continue;
                }
            }

            if (n == 0) {
                continue;
            }

            // sisäänrakennetut komennot
            if (strcmp(args[0], "exit") == 0) {
                if (n != 1) {
                    write(STDERR_FILENO, error_message, strlen(error_message));
                } else {
                    for (int i = 0; i < polku_n; i++) {
                        free(polut[i]);
                    }
                    free(rivi);
                    if (syote != stdin) {
                        fclose(syote);
                    }
                    exit(0);
                }
                continue;
            }

            if (strcmp(args[0], "cd") == 0) {
                if (n != 2 || chdir(args[1]) != 0) {
                    write(STDERR_FILENO, error_message, strlen(error_message));
                }
                continue;
            }

            if (strcmp(args[0], "path") == 0) {
                for (int i = 0; i < polku_n; i++) {
                    free(polut[i]);
                }
                polku_n = 0;

                for (int i = 1; i < n && polku_n < 64; i++) {
                    polut[polku_n] = strdup(args[i]);
                    polku_n++;
                }
                continue;
            }

            char polku[256];
            int loytyi = 0;

            // etsitään komento poluista
            for (int i = 0; i < polku_n; i++) {
                snprintf(polku, sizeof(polku), "%s/%s", polut[i], args[0]);
                if (access(polku, X_OK) == 0) {
                    loytyi = 1;
                    break;
                }
            }

            if (!loytyi) {
                write(STDERR_FILENO, error_message, strlen(error_message));
                continue;
            }

            pid_t pid = fork();
            if (pid == -1) {
                write(STDERR_FILENO, error_message, strlen(error_message));
                continue;
            }

            if (pid == 0) {
                if (tiedosto != NULL) {
                    int tiedosto_fd = open(tiedosto, O_WRONLY | O_CREAT | O_TRUNC, 0666);
                    if (tiedosto_fd == -1) {
                        write(STDERR_FILENO, error_message, strlen(error_message));
                        exit(1);
                    }
                    dup2(tiedosto_fd, STDOUT_FILENO);
                    dup2(tiedosto_fd, STDERR_FILENO);
                    close(tiedosto_fd);
                }

                execv(polku, args);
                exit(1);
            }

            lapsia++;
        }

        // odotetaan kaikki lapset
        for (int i = 0; i < lapsia; i++) {
            wait(NULL);
        }
    }

    return 0;
}
