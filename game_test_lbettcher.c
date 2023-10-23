#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

bool test_dummy(){
    return true;
}

bool test_game_new_empty(){
    game g=game_new_empty();
    for(int x=0;x<DEFAULT_SIZE;x++){
        for(int y=0;y<DEFAULT_SIZE;y++){
            if(game_get_color(g,x,y)!=EMPTY || game_get_constraint(g,x,y)!=UNCONSTRAINED){
                return false;
            }
        }
    }
    return true;
}


int main(int argc,char*argv[]){
    if(argc==1){
        return EXIT_FAILURE;
    }

    bool ok=false;
    if(strcmp(argv[1],"dummy")==0){
        ok=test_dummy();
    }
    if(strcmp(argv[1],"game_new_empty")==0){
        ok=test_game_new_empty();
    }

    if(ok==true){
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}
