#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

void print_help() {
  printf("- press 'w <i> <j>' to set square (i,j) white\n");
  printf("- press 'b <i> <j>' to set square (i,j) black\n");
  printf("- press 'e <i> <j>' to set square (i,j) empty\n");
  printf("- press 'z' to undo\n");
  printf("- press 'y' to redo\n");
  printf("- press 'r' to restart\n");
  printf("- press 'q' to quit\n");
}

void print_error(game g) {
  for (int ln = 0; ln < game_nb_rows(g); ln++) {
    for (int cl = 0; cl < game_nb_cols(g); cl++) {
      if (game_get_constraint(g, ln, cl) != -1) {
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
  g = game_default();
  /*constraint tabCons[12] = {-1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, -1};
  color tabCol[12] = {EMPTY, BLACK, WHITE, WHITE, WHITE, BLACK,
                      WHITE, BLACK, WHITE, WHITE, EMPTY, BLACK};
  g = game_new_ext(3, 4, tabCons, tabCol, true, FULL);
  */
  /*
  int k = 0;
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++, k++) {
      printf("\ni=%d;j=%d,k=%d\n", i, j, k);
      if (tabCons[k] != game_get_constraint(g, i, j)) {
        printf("erreur\n");
      }
      if (tabCol[k] != game_get_color(g, i, j)) {
        printf("erreur\n");
      }
    }
  }
  */
  // for testing get_next_square
  /*
  uint ie=0;
  uint je=0;
  for(int x=0;x<10;x++){
    for(int y=0;y<4;y++){
      bool test=true;
      test=game_get_next_square(g,x,y,UP,&ie,&je);
      if(test==false){
        printf("UP x=%d, y=%d\n",x,y);
        test=true;
      }
      test=game_get_next_square(g,x,y,DOWN,&ie,&je);
      if(test==false){
        printf("DOWN x=%d, y=%d\n",x,y);
        test=true;
      }
      test=game_get_next_square(g,x,y,RIGHT,&ie,&je);
      if(test==false){
        printf("RIGHT x=%d, y=%d\n",x,y);
        test=true;
      }
      test=game_get_next_square(g,x,y,LEFT,&ie,&je);
      if(test==false){
        printf("LEFT x=%d, y=%d\n",x,y);
        test=true;
      }
      test=game_get_next_square(g,x,y,UP_RIGHT,&ie,&je);
      if(test==false){
        printf("UP_RIGHT x=%d, y=%d\n",x,y);
        test=true;
      }
      test=game_get_next_square(g,x,y,UP_LEFT,&ie,&je);
      if(test==false){
        printf("UP_LEFT x=%d, y=%d\n",x,y);
        test=true;
      }
      test=game_get_next_square(g,x,y,DOWN_RIGHT,&ie,&je);
      if(test==false){
        printf("DOWN_RIGHT x=%d, y=%d\n",x,y);
        test=true;
      }
      test=game_get_next_square(g,x,y,DOWN_LEFT,&ie,&je);
      if(test==false){
        printf("DOWN_LEFT x=%d, y=%d\n",x,y);
        test=true;
      }
      printf("\n");
    }
  }
  */

  game_print(g);
  char userInput;
  int i, j, c;                                            
 
  /*
  game_play_move(g,2,2,WHITE);
  game_print(g);
  game_undo(g);
  game_print(g);
  game_redo(g);
  game_print(g);
  game_undo(g);
  game_print(g);
  */

  while (game_won(g) == false) {
    printf("\n");
    printf("? [<h> for help]\n>");
    scanf(" %c", &userInput);
    printf("\n");

    if (userInput == 'h' || userInput == 'H') {
      printf("action : help\n");
      print_help();
    } else if (userInput == 'z' || userInput == 'Z') {
      printf("action : undo\n");
      game_undo(g);
    } else if (userInput == 'y' || userInput == 'Y') {
      printf("action : redo\n");
      game_redo(g);
    } else if (userInput == 'r' || userInput == 'R') {
      printf("action : restart\n");
      game_restart(g);
    } else if (userInput == 'w' || userInput == 'W') {
      scanf("%d %d", &i, &j);
      if (i >= game_nb_rows(g) || i < 0 || j < 0 || j >= game_nb_cols(g)) {
        printf("action out of the grid - ERROR\n");
        return EXIT_SUCCESS;
      }
      printf("action: play move 'w' in square (%d,%d)\n", i, j);
      game_play_move(g, i, j, WHITE);
    } else if (userInput == 'b' || userInput == 'B') {
      scanf("%d %d", &i, &j);
      if (i >= game_nb_rows(g) || i < 0 || j < 0 || j >= game_nb_cols(g)) {
        printf("action out of the grid - ERROR\n");
        return EXIT_SUCCESS;
      }
      printf("action: play move 'b' in square (%d,%d)\n", i, j);
      game_play_move(g, i, j, BLACK);
    } else if (userInput == 'e' || userInput == 'E') {
      scanf("%d %d", &i, &j);
      if (i >= game_nb_rows(g) || i < 0 || j < 0 || j >= game_nb_cols(g)) {
        printf("action out of the grid - ERROR\n");
        return EXIT_SUCCESS;
      }
      printf("action: play move 'e' in square (%d,%d)\n", i, j);
      game_play_move(g, i, j, EMPTY);
    } else if (userInput == 'q' || userInput == 'Q') {
      printf("What a shame, you gave up :-(\n");
      if (g->undo) {
        queue_clear(g->undo);
      }
      if (g->redo) {
        queue_clear(g->redo);
      }
      return EXIT_SUCCESS;
    }
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    game_print(g);
    printf("\n");
    print_error(g);
  }
  printf("Congratulation, you win\n");
  game_print(g);
  game_delete(g);
  return EXIT_SUCCESS;
}