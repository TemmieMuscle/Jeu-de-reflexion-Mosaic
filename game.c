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
    if(arrayOfConstraint==NULL && arrayOfColor==NULL){
        fprintf(stderr,"erreur d'allocation");
        exit(EXIT_FAILURE);
    }
    
    for(int i=0;i<DEFAULT_SIZE;i++){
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
    g->constraints[(i-1)*(j-1)]=n;
}
 
void game_set_color (game g, uint i, uint j, color c){}
 
constraint game_get_constraint (cgame g, uint i, uint j){}
 
color game_get_color (cgame g, uint i, uint j){
    return g->colors[(i-1)*(j-1)];
}
 
bool game_get_next_square (cgame g, uint i, uint j, direction dir, uint *pi_next, uint *pj_next){}
 
status game_get_status (cgame g, uint i, uint j){}
 
int game_nb_neighbors (cgame g, uint i, uint j, color c){
    int count=0;
    
}
 
void game_play_move (game g, uint i, uint j, color c){}
 
bool game_won (cgame g){}
 
void game_restart (game g){
    for(int i=0;i<DEFAULT_SIZE*DEFAULT_SIZE;i++){
        g->colors[i]=EMPTY;
    }
}