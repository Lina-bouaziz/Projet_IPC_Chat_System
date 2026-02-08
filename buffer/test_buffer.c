/*Lina Bouaziz 12309752
je déclare qu'il s'agit de mon propre travail.
Ce travail a été réalisé intégralement par un être humain. */
#include "buffer.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFSZ 128
#define LINESZ 256

int main() {
    buffer *b = buff_create(STDIN_FILENO, BUFSZ);
    if (!b) {
        perror("buff_create");
        return EXIT_FAILURE;
    }

    char line[LINESZ];
    printf("Entrez :\n");

    while (!buff_eof(b)) {
        char *res = buff_fgets(b, line, LINESZ);
        if (res) {
            printf("Ligne lue : %s", line);
        }
    }

    buff_free(b);
    return EXIT_SUCCESS;
}


