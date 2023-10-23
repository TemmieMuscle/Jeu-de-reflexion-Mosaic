#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

bool test_dummy(void){
    return true;
}

bool test_game_copy(void){
    game g =game_default();
    game g_copy = game_copy(g);

    for (int i = 0; i<DEFAULT_SIZE; i++){
        for (int j = 0; j<DEFAULT_SIZE; j++){
            if (game_get_status(g,i,j) != game_get_status(g_copy,i,j)){
                return false;
            }
        }
    }
    return true;
}

bool test_game_equal(void){
    game g1 = game_default();
    game g2 = game_copy(g1);
    game g3 = game_new_empty();
    return ((game_equal(g1,g2)==true) && (game_equal(g1,g3)==false));
}




int main(int argc, char *argv[]){
    if (argc == 1){
        fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
        exit(EXIT_FAILURE);
    }

    fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
    bool ok = false;
    if (strcmp("dummy", argv[1]) == 0)
        ok = test_dummy();
    if (strcmp("game_copy", argv[1]) == 0)
        ok = test_game_copy();
    if (strcmp("game_equal", argv[1]) == 0)
        ok = test_game_equal();

    if (ok==true)
    {
        fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
        return EXIT_SUCCESS;
    }
    else
    {
        fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
        return EXIT_FAILURE;
    }
}