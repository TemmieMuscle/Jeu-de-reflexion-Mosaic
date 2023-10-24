#include <stdlib.h>
#include <stdio.h>
#include "game_aux.h"
#include "game.h"

void print_help(){
    printf("- press 'w <i> <j>' to set square (i,j) white\n");
    printf("- press 'b <i> <j>' to set square (i,j) black\n");
    printf("- press 'e <i> <j>' to set square (i,j) empty\n");
    printf("- press 'r' to restart");
    printf("- press 'q' to quit");
}

void print_error(game g){
    for (int ln = 0; ln < 5; ln++) {
       for (int cl = 0; cl < 5; cl++) {
            if (game_get_constraint(g,ln,cl)!=-1){
                char stat = game_get_status(g, ln, cl);
                if (stat == ERROR) {
                    printf("Square (%d, %d): error\n", ln, cl);
                } else if (stat == UNSATISFIED) {
                    printf("Square (%d, %d): unsatisfied\n", ln, cl);
                }
            }
       }
    }     
}

int main(void) {
    game g;
    g=game_default();
    game_print(g);
    printf("ess");
    game_print(g);
    char userInput;
    int i,j,c;
    while (game_won(g)==false) {
        printf("\n");
        printf("? [<h> for help]\n>");
        scanf(" %c", &userInput);
        printf("\n");

        if (userInput == 'h' || userInput == 'H') {
            printf("action : help");
            print_help();
        } else if (userInput == 'r' || userInput == 'R') {
            printf("action : restart");
            game_restart(g);
        } else if (userInput == 'w' || userInput == 'W') {
            scanf("%d %d", &i, &j);
            if(i>4 || i<0 ||j<0 ||j>4){
                printf("action out of the grid - ERROR");
                return EXIT_SUCCESS;
            }
            printf("action: play move 'w' in square (%d,%d)", i,j);
            game_play_move(g,i,j,WHITE);
        } else if (userInput == 'b' || userInput == 'B') {
            scanf("%d %d", &i, &j);
            if(i>4 || i<0 ||j<0 ||j>4){
                printf("action out of the grid - ERROR\n");
                return EXIT_SUCCESS;
            }
            printf("action: play move 'b' in square (%d,%d)", i,j);
            game_play_move(g,i,j,BLACK);
        } else if (userInput == 'e' || userInput == 'E') {
            scanf("%d %d", &i, &j);
            if(i>4 || i<0 ||j<0 ||j>4){
                printf("action out of the grid - ERROR");
                return EXIT_SUCCESS;
            }
            printf("action: play move 'e' in square (%d,%d)", i,j);
            game_play_move(g,i,j,EMPTY);            
        } else if (userInput == 'q' || userInput == 'Q') {
            printf("What a shame, you gave up :-(\n");
            return EXIT_SUCCESS;

        }
        while ((c = getchar()) != '\n' && c != EOF);
        game_print(g);
        printf("\n");
        print_error(g);

    }
    printf("Congratulation, you win\n");
    game_print(g);
    game_delete(g);
    return EXIT_SUCCESS;
}