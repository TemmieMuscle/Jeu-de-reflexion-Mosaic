#include <stdio.h>
#include <stdlib.h>

#include "game.h"

void game_print(cgame g) {}

game game_default(void) {
  constraint constraints[25] = {0,
                                UNCONSTRAINED,
                                UNCONSTRAINED,
                                3,
                                UNCONSTRAINED,
                                UNCONSTRAINED,
                                5,
                                UNCONSTRAINED,
                                UNCONSTRAINED,
                                UNCONSTRAINED,
                                UNCONSTRAINED,
                                UNCONSTRAINED,
                                4,
                                UNCONSTRAINED,
                                1,
                                6,
                                UNCONSTRAINED,
                                6,
                                3,
                                UNCONSTRAINED,
                                UNCONSTRAINED,
                                UNCONSTRAINED,
                                UNCONSTRAINED,
                                UNCONSTRAINED,
                                UNCONSTRAINED};
  color colors[25] = {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
                      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
                      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
                      EMPTY, EMPTY, EMPTY, EMPTY};
  game newgame = game_new(constraints, colors);
  return newgame;
}

game game_default_solution(void) {
  game g = game_default();
  color colorS[25] = {WHITE, WHITE, BLACK, WHITE, WHITE, WHITE, WHITE,
                      BLACK, WHITE, BLACK, BLACK, BLACK, BLACK, WHITE,
                      WHITE, BLACK, BLACK, WHITE, WHITE, WHITE, BLACK,
                      BLACK, BLACK, BLACK, WHITE};
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_color(g, i, j, colorS[(i * DEFAULT_SIZE) + j]);
    }
  }
  return g;
}
