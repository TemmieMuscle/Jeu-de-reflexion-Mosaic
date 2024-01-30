#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_tools.h"

game game_load(char *filename) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        fprintf(stderr,"Erreur lors de l'ouverture du fichier");
        exit(EXIT_FAILURE);
    }

    int c;
    while ((c = fgetc(file)) != EOF) {
        printf("%c", c);
    }

    fclose(file);
}

void game_save(cgame g, char *filename);
