#include "game_ext.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"

game game_new_ext(uint nb_rows, uint nb_cols, constraint *constraints,
                  color *colors, bool wrapping, neighbourhood neigh) {
  if (constraints == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }

  game newGame = game_new_empty_ext(nb_rows, nb_cols, wrapping, neigh);
  uint k = 0;
  if (colors != NULL) {
    for (uint i = 0; i < nb_rows; i++) {
      for (uint j = 0; j < nb_cols; j++, k++) {
        game_print(newGame);
        printf("i=%d,j=%d,k=%d\n", i, j, k);
        newGame->colors[k] = colors[k];
        newGame->constraints[k] = constraints[k];
        printf("constraint=%d\n", newGame->constraints[k]);

        // game_set_color(newGame,i,j,colors[k]);
        // game_set_constraint(newGame,i,j,constraints[k]);
      }
    }
  } else {
    for (uint i = 0; i < nb_rows; i++) {
      for (uint j = 0; j < nb_cols; j++, k++) {
        game_print(newGame);
        printf("i=%d,j=%d,k=%d\n", i, j, k);
        newGame->constraints[k] = constraints[k];
        printf("constraint=%d\n", newGame->constraints[k]);

        // game_set_color(newGame,i,j,colors[k]);
        // game_set_constraint(newGame,i,j,constraints[k]);
      }
    }
  }

  return newGame;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping,
                        neighbourhood neigh) {
  game newGame = malloc(sizeof(struct game_s));
  if (newGame == NULL) {
    fprintf(stderr, "erreur d'allocation");
    exit(EXIT_FAILURE);
  }

  constraint *Constraints = malloc(nb_rows * nb_cols * sizeof(constraint));
  if (Constraints == NULL) {
    free(newGame);
    fprintf(stderr, "erreur d'allocation");
    exit(EXIT_FAILURE);
  }

  color *Colors = malloc(nb_rows * nb_cols * sizeof(color));
  if (Colors == NULL) {
    free(newGame);
    free(Constraints);
    fprintf(stderr, "erreur d'allocation");
    exit(EXIT_FAILURE);
  }

  for (unsigned i = 0; i < nb_rows * nb_cols; i++) {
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

uint game_nb_rows(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->nbRows;
}

uint game_nb_cols(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->nbCols;
}

bool game_is_wrapping(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->isWrapping;
}

neighbourhood game_get_neighbourhood(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->neighbourhoodType;
}

void game_undo(game g) {
  if (g->undo.i) {
    g->redo.i = g->undo.i;
    g->redo.j = g->undo.j;
    g->redo.couleur = game_get_color(g, g->undo.i, g->undo.j);
    game_play_move(g, g->undo.i, g->undo.j, g->undo.couleur);
  }
}

void game_redo(game g) {
  if (g->redo.i) {
    g->undo.i = g->redo.i;
    g->undo.j = g->redo.j;
    g->undo.couleur = g->redo.couleur;
    game_play_move(g, g->redo.i, g->redo.j, g->redo.couleur);
  }
}