#include "game.h"
#include <stdlib.h>
#include <stdio.h>

void game_print (cgame g){}
 
game game_default (void){   
    constraint constraints[25] = {0, UNCONSTRAINED, UNCONSTRAINED, 3, UNCONSTRAINED,UNCONSTRAINED,5,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,4,UNCONSTRAINED,1,6,UNCONSTRAINED,6,3,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED};
    color colors[25] = {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY};
    game newgame = game_new(constraints, colors);
    return newgame;
    }
    
 
game game_default_solution (void){}
