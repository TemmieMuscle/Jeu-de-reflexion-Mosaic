#include "game_ext.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_struct.h"

game game_new_ext(uint nb_rows, uint nb_cols, constraint *constraints,
                  color *colors, bool wrapping, neighbourhood neigh);

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping,
                        neighbourhood neigh);

uint game_nb_rows(cgame g){
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->nbRows;
}

uint game_nb_cols(cgame g){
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
  if (g->undo != NULL) {
    g->redo = g;
    g = game_copy(g->undo);
  }
}

void game_redo(game g) {
  if (g->redo != NULL) {
    g->undo = g;
    g = game_copy(g->redo);
  }
}