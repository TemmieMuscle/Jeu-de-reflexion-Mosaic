#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_tools.h"
#include "game.h"
#include "game_ext.h"
#include "game_aux.h"


game game_load(char *filename) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        fprintf(stderr,"Erreur lors de l'ouverture du fichier\n");
        exit(EXIT_FAILURE);
    }

    int c;
    int pos=0;
    int count=0;
    int count2=0;
    int rows;
    int col;
    bool wrap;
    int neigh_type;
    int i=0,j=0;
    //bool isColor;
    //char color;
    //char constraint;
    game g;
    while ((c = fgetc(file)) != EOF) {
        count ++;
        pos++;
        if (count <= 7) {
            if (count == 1) {
                rows = c - '0';
            }
            if (count == 3) {
                col = c - '0';
            }
            if (count == 5) {
                wrap = c - '0';
            }
            if (count == 7) {
                neigh_type = c - '0';
                printf("\nrow=%d, col=%d, wrap=%d, neight=%d\n",rows,col,wrap,neigh_type);

                g=game_new_empty_ext(rows,col,wrap,neigh_type);
                printf("ff\n\n");
            }
        } else {
            if (c == 'e' || c == 'E') {
                game_set_color(g, i, j, EMPTY);
                count2++;
            } else if( c== 'w' || c== 'W'){
                game_set_color(g, i, j, WHITE);
                count2++;
            } else if( c== 'b' || c== 'B'){
                game_set_color(g, i, j, BLACK);
                count2++;
            } else if( 0<=c - '0' && c - '0'<=9){
                game_set_constraint(g, i, j, c-'0');
                count2++;
            } else {
                fprintf(stderr,"Erreur de charactères dans le fichier save : '%c' avec pos = %d\n",c,pos);
                exit(EXIT_FAILURE);
            }
        }
        if (c==10) {
            i++;
            if (i == col) {
                i = 0;
                j++;
            }
            if (j == rows) {
                break; // Exit the loop if we have read all the rows
            }
        }
    }

    fclose(file);
    return g;
}

void game_save(cgame g, char *filename){
    FILE* resultat = fopen(filename, "w");
    if (resultat == NULL){
        fprintf(stderr,"Création du fichier save ratée\n");
        exit(EXIT_FAILURE);
    }
    int nb_cols = game_nb_cols(g);
    int nb_rows = game_nb_rows(g);
    int wapping = game_is_wrapping(g);
    neighbourhood c = game_get_neighbourhood(g);
    int neigh_type = 0; //De base initialisé a 0 pour FULL
    if(c == ORTHO){
        neigh_type = 1;
    }
    else if(c == FULL_EXCLUDE){
        neigh_type = 2;
    }
    else if(c == ORTHO_EXCLUDE){
        neigh_type = 3;
    }
    fprintf(resultat, "%d %d %d %d\n" ,nb_rows, nb_cols, wapping, neigh_type);
    for (int i = 0; i<nb_rows; i++){
        for(int j =0; j<nb_cols;j++){
            char constaint;
            if (game_get_constraint(g,i,j) != UNCONSTRAINED){
                constaint = game_get_constraint(g,i,j)+'0';
            }
            else {
                constaint = '-';
            }

            char color = 'e';
            if(game_get_color(g,i,j) == WHITE){
                color = 'w';
            }
            if(game_get_color(g,i,j) == BLACK){
                color = 'b';
            }
            fprintf(resultat,"%c%c", constaint,color);
        }
        if(i!=nb_rows){
            fprintf(resultat, "\n");
        }
    }
    fclose(resultat);
}
