#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "game_aux.h"


int test_dummy(void)
{
    return EXIT_SUCCESS;
}

int test_game_play_move(void){
    game g;
    g=game_default();
    game_play_move(g,1,1,WHITE);
    if(game_get_color(g,1,1)==WHITE){
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
    }

int main(int argc, char *argv[]){
    if (argc !=2){
        return EXIT_FAILURE;
    }
    if (strcmp("dummy", argv[1]) == 0) {
            int result=test_dummy();
        return result;
    }
    if (strcmp("game_play_move", argv[1]) == 0) {
            int result=test_game_play_move();
        return result;
    }
    return EXIT_FAILURE;
}

