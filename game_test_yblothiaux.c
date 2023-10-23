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

bool test_game_default_solution(void){
    int constraint_size= DEFAULT_SIZE * DEFAULT_SIZE;
    constraint constraints[constraint_size];
    color colors[] = {WHITE, WHITE, BLACK, WHITE, WHITE,
                      WHITE, WHITE, BLACK, WHITE, BLACK,
                      BLACK, BLACK, BLACK, WHITE, WHITE,
                      BLACK, BLACK, WHITE, WHITE, WHITE,
                      BLACK, BLACK, BLACK, BLACK, WHITE};
    for (int i =0; i<constraint_size;i++){
        constraints[i] = UNCONSTRAINED;
    }
    constraints[0] = 0;
    constraints[3] = 3;
    constraints[6] = 5;
    constraints[12] = 4;
    constraints[14] = 1;
    constraints[15] = 6;
    constraints[17] = 6;
    constraints[18] = 3;
    game soluce=game_new(constraints,colors);
    return (game_equal(game_default_solution(), soluce));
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
    if (strcmp("game_default_solution", argv[1]) == 0)
        ok = test_game_default_solution();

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