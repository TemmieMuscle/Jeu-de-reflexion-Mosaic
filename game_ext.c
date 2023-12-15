#include "game_ext.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_struct.h"

game game_new_ext(uint nb_rows, uint nb_cols, constraint *constraints,
                  color *colors, bool wrapping, neighbourhood neigh)
{
  if (constraints == NULL || colors==NULL)
  {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }

  if(sizeof(colors)/sizeof(color)!=nb_cols*nb_rows || sizeof(constraints)/sizeof(constraint)!=nb_cols*nb_rows){
    fprintf(stderr, "Constraints or colors array didnt have the same size than the size of the game\n");
    exit(EXIT_FAILURE);  
  }

  game newGame = game_new_empty_ext(nb_rows, nb_cols, wrapping, neigh);
  for (unsigned i = 0; i < nb_rows * nb_cols; i++)
  {
    newGame->colors[i] = colors[i];
    newGame->constraints[i] = constraints[i];
  }

  return newGame;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping,
                        neighbourhood neigh)
{
  game newGame = malloc(sizeof(struct game_s));
  if (newGame == NULL)
  {
    fprintf(stderr, "erreur d'allocation");
    exit(EXIT_FAILURE);
  }

  constraint *Constraints = malloc(nb_rows * nb_cols * sizeof(constraint));
  if (Constraints == NULL)
  {
    free(newGame);
    fprintf(stderr, "erreur d'allocation");
    exit(EXIT_FAILURE);
  }

  color *Colors = malloc(nb_rows * nb_cols * sizeof(color));
  if (Colors == NULL)
  {
    free(newGame);
    free(Constraints);
    fprintf(stderr, "erreur d'allocation");
    exit(EXIT_FAILURE);
  }

  for (unsigned i = 0; i < nb_rows * nb_cols; i++)
  {
    Colors[i] = EMPTY;
    Constraints[i] = UNCONSTRAINED;
  }
  newGame->constraints = Constraints;
  newGame->colors = Colors;
  newGame->nbCols = nb_cols;
  newGame->nbRows = nb_rows;
  newGame->isWrapping = wrapping;
  newGame->neighbourhoodType = neigh;
  return newGame;
}

uint game_nb_rows(cgame g)
{
  if (g == NULL)
  {
    exit(EXIT_FAILURE);
  }
  return g->nbRows;
}

uint game_nb_cols(cgame g)
{
  if (g == NULL)
  {
    exit(EXIT_FAILURE);
  }
  return g->nbCols;
}

bool game_is_wrapping(cgame g)
{
  if (g == NULL)
  {
    exit(EXIT_FAILURE);
  }
  return g->isWrapping;
}

neighbourhood game_get_neighbourhood(cgame g)
{
  if (g == NULL)
  {
    exit(EXIT_FAILURE);
  }
  return g->neighbourhoodType;
}

void game_undo(game g)
{
  if (g->undo.i)
  {
    g->redo.i = g->undo.i;
    g->redo.j = g->undo.j;
    g->redo.couleur = game_get_color(g, g->undo.i, g->undo.j);
    game_play_move(g, g->undo.i, g->undo.j, g->undo.couleur);
  }
}

void game_redo(game g)
{
  if (g->redo.i)
  {
    g->undo.i = g->redo.i;
    g->undo.j = g->redo.j;
    g->undo.couleur = g->redo.couleur;
    game_play_move(g, g->redo.i, g->redo.j, g->redo.couleur);
  }
}