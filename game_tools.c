#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_tools.h"
#include "game.h"
#include "game_ext.h"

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

void game_save(cgame g, char *filename){
    FILE* resultat = fopen(filename, "w");
    if (resultat != NULL){
        exit(EXIT_FAILURE);
    }
    int nb_cols = game_nb_cols(g);
    int nb_rows = game_nb_rows(g);
    int wapping = game_is_wrapping(g);
    neighbourhood neigh_type = game_get_neighbourhood(g);
    int neigh_type_int;
    if(neigh_type == FULL){
        neigh_type_int = 0;
    }
    else if(neigh_type == ORTHO){
        neigh_type_int = 1;
    }
    else if(neigh_type == FULL_EXCLUDE){
        neigh_type_int = 2;
    }
    else if(neigh_type == ORTHO_EXCLUDE){
        neigh_type_int = 3;
    }
    fprintf(resultat, nb_rows+" "+nb_cols+" "+wapping+" "+neigh_type_int+"\n");
    for (int i = 0; i<nb_rows; i++){
        for(int j =0; j<nb_cols;j++){

        }
    }
}
