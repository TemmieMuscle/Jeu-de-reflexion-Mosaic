#include <stdbool.h>
#include <stdlib.h>
#include "game.h"
#include <stdio.h>

struct game_s{
    constraint *constraints;
    color *colors;
};


game game_new (constraint *constraints, color *colors){
    struct game_s* newGame=malloc(sizeof(struct game_s));

    constraint* arrayOfConstraint=malloc(DEFAULT_SIZE*sizeof(constraint));
    color* arrayOfColor=malloc(DEFAULT_SIZE*sizeof(color));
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
 
game game_new_empty (void){}
 
game game_copy (cgame g){
    cgame g2;
    for(int i=0;i<DEFAULT_SIZE*DEFAULT_SIZE;i++){
        g2->colors[i]=g->colors[i];
        g2->constraints[i]=g->constraints[i];
    }
    return g2;
}
 
bool game_equal (cgame g1, cgame g2){}
 
void game_delete (game g){}
 
void game_set_constraint (game g, uint i, uint j, constraint n){
    g->constraints[i*j]=n;
}
 
void game_set_color (game g, uint i, uint j, color c){}
 
constraint game_get_constraint (cgame g, uint i, uint j){}
 
color game_get_color (cgame g, uint i, uint j){
    return g->colors[i*j];
}
 
bool game_get_next_square (cgame g, uint i, uint j, direction dir, uint *pi_next, uint *pj_next){}
 
status game_get_status (cgame g, uint i, uint j){}
 
int game_nb_neighbors(cgame g, uint i, uint j, color c) {
    int count = 0;

    // Vérification de la case au-dessus de (i, j)
    if (i > 0 && game_get_color(g, i - 1, j) == BLACK) {
        count++;
    }

    // Vérification de la case à gauche de (i, j)
    if (j > 0 && game_get_color(g, i, j - 1) == BLACK) {
        count++;
    }

    // Vérification de la case en-dessous de (i, j)
    if (i < game_width(g) - 1 && game_get_color(g, i + 1, j) == BLACK) {
        count++;
    }

    // Vérification de la case à droite de (i, j)
    if (j < game_height(g) - 1 && game_get_color(g, i, j + 1) == BLACK) {
        count++;
    }

    // Vérifications des cases en diagonale supérieure gauche, supérieure droite,
    // inférieure gauche et inférieure droite

    // Diagonale supérieure gauche
    if (i > 0 && j > 0 && game_get_color(g, i - 1, j - 1) == BLACK) {
        count++;
    }

    // Diagonale supérieure droite
    if (i > 0 && j < game_height(g) - 1 && game_get_color(g, i - 1, j + 1) == BLACK) {
        count++;
    }

    // Diagonale inférieure gauche
    if (i < game_width(g) - 1 && j > 0 && game_get_color(g, i + 1, j - 1) == BLACK) {
        count++;
    }

    // Diagonale inférieure droite
    if (i < game_width(g) - 1 && j < game_height(g) - 1 && game_get_color(g, i + 1, j + 1) == BLACK) {
        count++;
    }

    return count;
}

 
void game_play_move (game g, uint i, uint j, color c){}
 
bool game_won (cgame g){}
 
void game_restart (game g){
    for(int i=0;i<DEFAULT_SIZE*DEFAULT_SIZE;i++){
        g->colors[i]=EMPTY;
    }
}
