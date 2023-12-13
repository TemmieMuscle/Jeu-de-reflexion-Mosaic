#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

void print_help()
{
  printf("- press 'w <i> <j>' to set square (i,j) white\n");
  printf("- press 'b <i> <j>' to set square (i,j) black\n");
  printf("- press 'e <i> <j>' to set square (i,j) empty\n");
  printf("- press 'r' to restart\n");
  printf("- press 'q' to quit\n");
}

void print_error(game g)
{
  for (int ln = 0; ln < 5; ln++)
  {
    for (int cl = 0; cl < 5; cl++)
    {
      if (game_get_constraint(g, ln, cl) != -1)
      {
        char stat = game_get_status(g, ln, cl);
        if (stat == ERROR)
        {
          printf("Square (%d, %d): error\n", ln, cl);
        }
        else if (stat == UNSATISFIED)
        {
          printf("Square (%d, %d): unsatisfied\n", ln, cl);
        }
      }
    }
  }
}

int main(void)
{
  game g;
  g = game_default();

  // for testing get_next_square
  /**
  g->isWrapping=true;
  g->nbCols=5;
  g->nbRows=5;
  uint ie=0;
  uint je=0;
  bool res=game_get_next_square(g,0,4,UP_LEFT,&ie,&je);
  printf("res=%d,ie=%d, ye=%d",res,ie,je);
  **/

  game_print(g);
  char userInput;
  int i, j, c;

  /* test undo redo
  game_play_move(g,2,2,WHITE);
  game_print(g);
  game_undo(g);
  game_print(g);
  game_redo(g);
  game_print(g);
  game_undo(g);
  game_print(g);
  */

  while (game_won(g) == false)
  {

    printf("\n");
    printf("? [<h> for help]\n>");
    scanf(" %c", &userInput);
    printf("\n");

    if (userInput == 'h' || userInput == 'H')
    {
      printf("action : help\n");
      print_help();
    }
    else if (userInput == 'r' || userInput == 'R')
    {
      printf("action : restart\n");
      game_restart(g);
    }
    else if (userInput == 'w' || userInput == 'W')
    {
      scanf("%d %d", &i, &j);
      if (i > 4 || i < 0 || j < 0 || j > 4)
      {
        printf("action out of the grid - ERROR\n");
        return EXIT_SUCCESS;
      }
      printf("action: play move 'w' in square (%d,%d)\n", i, j);
      game_play_move(g, i, j, WHITE);
    }
    else if (userInput == 'b' || userInput == 'B')
    {
      scanf("%d %d", &i, &j);
      if (i > 4 || i < 0 || j < 0 || j > 4)
      {
        printf("action out of the grid - ERROR\n");
        return EXIT_SUCCESS;
      }
      printf("action: play move 'b' in square (%d,%d)\n", i, j);
      game_play_move(g, i, j, BLACK);
    }
    else if (userInput == 'e' || userInput == 'E')
    {
      scanf("%d %d", &i, &j);
      if (i > 4 || i < 0 || j < 0 || j > 4)
      {
        printf("action out of the grid - ERROR\n");
        return EXIT_SUCCESS;
      }
      printf("action: play move 'e' in square (%d,%d)\n", i, j);
      game_play_move(g, i, j, EMPTY);
    }
    else if (userInput == 'q' || userInput == 'Q')
    {
      printf("What a shame, you gave up :-(\n");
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