#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include "game.h"
#include "game_aux.h"

bool test_dummy(){
    return true;
}

bool test_game_new_empty(){
    game g=game_new_empty();
    assert(g);
    for(int x=0;x<DEFAULT_SIZE;x++){
        for(int y=0;y<DEFAULT_SIZE;y++){
            if(game_get_color(g,x,y)!=EMPTY || game_get_constraint(g,x,y)!=UNCONSTRAINED){
                game_delete(g);
                return false;
            }
        }
    }
    game_delete(g);
    return true;
}

bool test_game_default(){
    game g=game_default();
    for(int x=0;x<DEFAULT_SIZE;x++){
        for(int y=0;y<DEFAULT_SIZE;y++){
            if(game_get_color(g,x,y)!=EMPTY){game_delete(g);return false;}
            if(x==0 && y==0){ 
                if(game_get_constraint(g,x,y)!=0){game_delete(g);return false;}
            }
            else if(x==0 && y==3){ 
                if(game_get_constraint(g,x,y)!=3){game_delete(g);return false;}
            }
            else if(x==1 && y==1){ 
                if(game_get_constraint(g,x,y)!=5){game_delete(g);return false;}
            }
            else if(x==2 && y==2){ 
                if(game_get_constraint(g,x,y)!=4){game_delete(g);return false;}
            }
            else if(x==2 && y==4){ 
                if(game_get_constraint(g,x,y)!=1){game_delete(g);return false;}
            }
            else if(x==3 && y==0){ 
                if(game_get_constraint(g,x,y)!=6){game_delete(g);return false;}
            }
            else if(x==3 && y==2){ 
                if(game_get_constraint(g,x,y)!=6){game_delete(g);return false;}
            }
            else if(x==3 && y==3){ 
                if(game_get_constraint(g,x,y)!=3){game_delete(g);return false;}
            }
            else{
                if(game_get_constraint(g,x,y)!=-1){game_delete(g);return false;}
            }      
        }
    }
    game_delete(g);
    return true;
}

bool test_game_get_status(){
    game g=game_default();
    if(game_get_status(g,0,0)!=UNSATISFIED){game_delete(g);return false;}
    game_set_color(g,0,0,WHITE);
    game_set_color(g,0,1,WHITE);
    game_set_color(g,1,0,WHITE);
    game_set_color(g,1,1,WHITE);
    if(game_get_status(g,0,0)!=SATISFIED){game_delete(g);return false;}
    game_set_color(g,0,1,BLACK);
    if(game_get_status(g,0,0)!=ERROR){game_delete(g);return false;}
    if(game_get_status(g,3,3)!=UNSATISFIED){game_delete(g);return false;}
    game_delete(g);
    return true;
}

bool test_game_get_constraint(){
    game g=game_default();
    if(game_get_constraint(g,0,0)!=0){game_delete(g);return false;}
    if(game_get_constraint(g,0,1)!=-1){game_delete(g);return false;}
    game_delete(g);
    return true;
}

bool test_game_set_constraint(){
    game g=game_new_empty();
    game_set_constraint(g,0,0,0);
    if(game_get_constraint(g,0,0)!=0){game_delete(g);return false;}
    game_set_constraint(g,0,0,-1);
    if(game_get_constraint(g,0,0)!=-1){game_delete(g);return false;}
    game_delete(g);
    return true;
}

bool test_game_won(){
    game g=game_default_solution();
    if(game_won(g)!=true){
        game_delete(g);
        return false;
    }
    game_delete(g);
    game gg=game_default();
    for(int x=0;x<DEFAULT_SIZE;x++){
        for(int y=0;y<DEFAULT_SIZE;y++){
           game_set_color(gg,x,y,WHITE);
        }
    }
    
    game_set_color(gg,1,1,BLACK);
    game_set_constraint(gg,1,1,6);
    if(game_won(gg)!=false){game_delete(gg);return false;}
    game_delete(gg);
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
    if(strcmp(argv[1],"game_default")==0){
        ok=test_game_default();
    }
    if(strcmp(argv[1],"game_get_status")==0){
        ok=test_game_get_status();
    }
    if(strcmp(argv[1],"game_get_constraint")==0){
        ok=test_game_get_constraint();
    }
    if(strcmp(argv[1],"game_set_constraint")==0){
        ok=test_game_set_constraint();
    }
    if(strcmp(argv[1],"game_won")==0){
        ok=test_game_won();
    }

    if(ok==true){
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}
