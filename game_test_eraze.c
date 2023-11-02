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
        game_delete(g);
        return EXIT_SUCCESS;
    }
    game_delete(g);
    return EXIT_FAILURE;
}

int test_game_get_next_square(void){
    game g;
    g=game_default();
    unsigned int *pi_next = malloc(sizeof(unsigned int));
    unsigned int *pj_next = malloc(sizeof(unsigned int));
    if(game_get_next_square(g,1,1,DOWN,pi_next,pj_next)==true && game_get_next_square(g,1,1,UP,pi_next,pj_next)==true && game_get_next_square(g,1,1,LEFT,pi_next,pj_next)==true && game_get_next_square(g,1,1,RIGHT,pi_next,pj_next)==true && game_get_next_square(g,0,0,UP,pi_next,pj_next)==false && game_get_next_square(g,0,0,LEFT,pi_next,pj_next)==false && game_get_next_square(g,DEFAULT_SIZE-1,DEFAULT_SIZE-1,DOWN,pi_next,pj_next)==false && game_get_next_square(g,DEFAULT_SIZE-1,DEFAULT_SIZE-1,RIGHT,pi_next,pj_next)==false ){
        free(pi_next);
        free(pj_next);
        game_delete(g);
        return EXIT_SUCCESS;
    }
    free(pi_next);
    free(pj_next);
    game_delete(g);
    return EXIT_FAILURE;
}

int test_game_set_color(void){
    game g;
    g=game_default();
    game_set_color(g,1,1,WHITE);
    if(game_get_color(g,1,1)==WHITE){
        game_delete(g);
        return EXIT_SUCCESS;
    }
    game_delete(g);
    return EXIT_FAILURE;
}

int test_game_delete(void){
    game g;
    g=game_default();
    game_delete(g);
    /*
    if(g){
        return EXIT_SUCCESS;
    }
    free(g);
    return EXIT_FAILURE;
    */
    free(g);
    return EXIT_SUCCESS;
}

int test_game_print(void){
    game g;
    g=game_default();
    game_print(g);
    game_delete(g);
    return EXIT_SUCCESS;
}

int test_game_new(void){
    game g;
    game g2;
    g2=game_default();
    constraint constraints[25] = {0, UNCONSTRAINED, UNCONSTRAINED, 3, UNCONSTRAINED,UNCONSTRAINED,5,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,4,UNCONSTRAINED,1,6,UNCONSTRAINED,6,3,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED,UNCONSTRAINED};
    color colors[25] = {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY,EMPTY};
    g = game_new(constraints, colors);
    if(game_equal(g,g2)){
        game_delete(g);
        game_delete(g2);
        return EXIT_SUCCESS;
    }
    game_delete(g);
    game_delete(g2);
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
    if (strcmp("game_get_next_square", argv[1]) == 0) {
            int result=test_game_get_next_square();
        return result;
    }
    if (strcmp("game_set_color", argv[1]) == 0) {
            int result=test_game_set_color();
        return result;
    }
    if (strcmp("game_delete", argv[1]) == 0) {
            int result=test_game_delete();
        return result;
    }
    if (strcmp("game_print", argv[1]) == 0) {
            int result=test_game_print();
        return result;
    }
    if (strcmp("game_new", argv[1]) == 0) {
            int result=test_game_new();
        return result;
    }
    return EXIT_FAILURE;
}

