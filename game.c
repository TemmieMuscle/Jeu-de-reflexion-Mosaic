#include <stdbool.h>
#include <stdlib.h>
#include "game.h"
#include <stdio.h>

struct game_s{
    constraint *constraints;
    color *colors;
};

game game_new (constraint *constraints, color *colors){
    game newGame=malloc(sizeof(struct game_s));

    constraint* arrayOfConstraint=malloc(DEFAULT_SIZE*DEFAULT_SIZE*sizeof(constraint));
    color* arrayOfColor=malloc(DEFAULT_SIZE*DEFAULT_SIZE*sizeof(color));

    if(arrayOfConstraint==NULL || arrayOfColor==NULL){
        fprintf(stderr,"erreur d'allocation");
        exit(EXIT_FAILURE);
    }
    
    for(int i=0;i<DEFAULT_SIZE*DEFAULT_SIZE;i++){
        arrayOfColor[i]=colors[i];
        arrayOfConstraint[i]=constraints[i];
    }
    
    newGame->constraints=arrayOfConstraint;
    newGame->colors=arrayOfColor;

    return newGame;
}
 
game game_new_empty (void){
    game newGame=malloc(sizeof(struct game_s));

    constraint* arrayOfConstraint=malloc(DEFAULT_SIZE*DEFAULT_SIZE*sizeof(constraint));
    color* arrayOfColor=malloc(DEFAULT_SIZE*DEFAULT_SIZE*sizeof(color));

    if(arrayOfConstraint==NULL || arrayOfColor==NULL){
        fprintf(stderr,"erreur d'allocation");
        exit(EXIT_FAILURE);
    }
    
    for(int i=0;i<DEFAULT_SIZE*DEFAULT_SIZE;i++){
        arrayOfColor[i]=EMPTY;
        arrayOfConstraint[i]=UNCONSTRAINED;
    }
    
    newGame->constraints=arrayOfConstraint;
    newGame->colors=arrayOfColor;

    return newGame;
}
 
game game_copy (cgame g){
    game g2=game_new_empty();
    for(int i=0;i<DEFAULT_SIZE;i++){
        for(int j=0;j<DEFAULT_SIZE;j++){
            game_set_color(g2,i,j,game_get_color(g,i,j));
            game_set_constraint(g2,i,j,game_get_constraint(g,i,j));
        }
    }
    return g2;
}
 
bool game_equal (cgame g1, cgame g2){
    if(g1==NULL || g2==NULL){
        fprintf(stderr,"arguments invalides");
        exit(EXIT_FAILURE);
    }
    for(int i=0;i<DEFAULT_SIZE;i++){
        for(int j=0;j<DEFAULT_SIZE;j++){
            if(game_get_color(g1,i,j)!=game_get_color(g2,i,j)){
                return false;
            }
            if(game_get_constraint(g1,i,j)!=game_get_constraint(g2,i,j)){
                return false;
            }
        }
    }
    return true;
}
 
void game_delete (game g){
    if(g==NULL){
        return;
    }
    if(g->constraints!=NULL){
        free(g->constraints);
    }
    if(g->colors!=NULL){
        free(g->colors);
    }
    free(g);
}
 
void game_set_constraint (game g, uint i, uint j, constraint n){
    if(g==NULL){
        fprintf(stderr,"arguments invalides");
        exit(EXIT_FAILURE);
    }
    g->constraints[(i*DEFAULT_SIZE)+j]=n;
}

color game_get_color (cgame g, uint i, uint j){
    if(g==NULL){
        fprintf(stderr,"arguments invalides");
        exit(EXIT_FAILURE);
    }
    return g->colors[(i*DEFAULT_SIZE)+j];
}
 
void game_set_color (game g, uint i, uint j, color c){
    if(g==NULL){
        fprintf(stderr,"arguments invalides");
        exit(EXIT_FAILURE);
    }
    g->colors[(i*DEFAULT_SIZE)+j]=c;
}

constraint game_get_constraint (cgame g, uint i, uint j){
    if(g==NULL){
        fprintf(stderr,"arguments invalides");
        exit(EXIT_FAILURE);
    }
    return g->constraints[(i*DEFAULT_SIZE)+j];   
}
 
bool game_get_next_square (cgame g, uint i, uint j, direction dir, uint *pi_next, uint *pj_next) {
    if (g == NULL || pi_next == NULL || pj_next == NULL) {
        fprintf(stderr,"arguments invalides");
        exit(EXIT_FAILURE);
    }
    if (dir == UP && i > 0) {
        *pi_next = i - 1;
        *pj_next = j;
    } else if (dir == DOWN && i < DEFAULT_SIZE - 1) {
        *pi_next = i + 1;
        *pj_next = j;
    } else if (dir == LEFT && j > 0) {
        *pi_next = i;
        *pj_next = j - 1;
    } else if (dir == RIGHT && j < DEFAULT_SIZE - 1) {
        *pi_next = i;
        *pj_next = j + 1;
    } else {
        return false; // Mauvaise valeur de direction
    }
    return true;
}

 
status game_get_status(cgame g, uint i, uint j) {
    if(g==NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE){
        fprintf(stderr,"arguments invalides");
        exit(EXIT_FAILURE);
    }
    
    int cases_Noires = 0;
    int cases_Vides = 0;

    // on compte le nombre de cases noires et vides
    for (int ligne = i - 1; ligne <= i + 1; ligne++) {
        for (int colonne = j - 1; colonne <= j + 1; colonne++) {
            if (ligne >= 0 && ligne < DEFAULT_SIZE && colonne >= 0 && colonne < DEFAULT_SIZE) {
                if (game_get_color(g, ligne, colonne) == BLACK) {
                    cases_Noires ++;
                } 
                else if (game_get_color(g, ligne, colonne) == EMPTY) {
                    cases_Vides ++;
                }
            }
        }
    }

    // on vérifie si la contrainte est respecté
    int contrainte = game_get_constraint(g,i,j);
    if (cases_Noires > contrainte) {
        return ERROR;
    } else if (cases_Noires == contrainte && cases_Vides == 0) {
        return SATISFIED;
    } else {
        return UNSATISFIED;
    }
}


int game_nb_neighbors(cgame g, uint i, uint j, color c) {
    if(g==NULL){
        fprintf(stderr,"arguments invalides");
        exit(EXIT_FAILURE);
    }
    int count = 0;
    uint size = DEFAULT_SIZE;

    // Vérification de la case (i, j)
    if (game_get_color(g, i, j) == c) {
        count++;
    }

    // Vérification de la case au-dessus de (i, j)
    if (i > 0 && game_get_color(g, i - 1, j) == c) {
        count++;
    }

    // Vérification de la case à gauche de (i, j)
    if (j > 0 && game_get_color(g, i, j - 1) == c) {
        count++;
    }

    // Vérification de la case en-dessous de (i, j)
    if (i < size - 1 && game_get_color(g, i + 1, j) == c) {
        count++;
    }

    // Vérification de la case à droite de (i, j)
    if (j < size - 1 && game_get_color(g, i, j + 1) == c) {
        count++;
    }

    // Vérifications des cases en diagonale supérieure gauche, supérieure droite,
    // inférieure gauche et inférieure droite

    // Diagonale supérieure gauche
    if (i > 0 && j > 0 && game_get_color(g, i - 1, j - 1) == c) {
        count++;
    }

    // Diagonale supérieure droite
    if (i > 0 && j < size - 1 && game_get_color(g, i - 1, j + 1) == c) {
        count++;
    }

    // Diagonale inférieure gauche
    if (i < size - 1 && j > 0 && game_get_color(g, i + 1, j - 1) == c) {
        count++;
    }

    // Diagonale inférieure droite
    if (i < size - 1 && j < size - 1 && game_get_color(g, i + 1, j + 1) == c) {
        count++;
    }

    return count;
}

 
void game_play_move (game g, uint i, uint j, color c){
    if(g==NULL){
        fprintf(stderr,"arguments invalides");
        exit(EXIT_FAILURE);
    }
    if(i < DEFAULT_SIZE && j < DEFAULT_SIZE){
        if(c == BLACK || c == WHITE || c == EMPTY){
            game_set_color(g,i,j,c);
        }
        else{
            fprintf(stderr,"couleur invalide");
            exit(EXIT_FAILURE);
        }
    }else{
        fprintf(stderr,"coordonées invalides");
        exit(EXIT_FAILURE);
    }
}
 
bool game_won (cgame g) {
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_color(g,i,j) != WHITE && game_get_color(g,i,j) != BLACK){ //Vérification si la case sois bien blanche ou noire
                return false;
            }
            if (game_get_constraint(g, i, j) == UNCONSTRAINED) {
                return false;
            }
        }
    }
    return true;
}
 
void game_restart (game g){
    for(int i=0;i<DEFAULT_SIZE*DEFAULT_SIZE;i++){
        g->colors[i]=EMPTY;
    }
}