#include "game.h"

void game_print (cgame g){}
 
game game_default (void){}
 
game game_default_solution (void){
    game g=game_default();
    color colorS[25] = {WHITE, WHITE, BLACK, WHITE, WHITE, WHITE, WHITE, BLACK, WHITE, BLACK, BLACK, BLACK, BLACK, WHITE, WHITE,BLACK,BLACK,WHITE,WHITE,WHITE,BLACK,BLACK,BLACK,BLACK,WHITE};
    for(int i=0;i<DEFAULT_SIZE*DEFAULT_SIZE;i++){
        g->colors[i]=colorS[i];
    }
    return g;
}
