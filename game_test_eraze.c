#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"


bool test_dummy(void) { return true; }

bool test_dummy2(void) { return true; }

/*
bool test_game_play_move(void){}
bool test_game_get_next_square(void){}
bool test_game_set_color(void){}
bool test_game_delete(void){}
bool test_game_print(void){}
bool test_game_new(void){}
*/

bool test_game_play_move(void) {
  game g;
  g = game_default();
  game_play_move(g, 1, 1, WHITE);
  color temp = game_get_color(g, 1, 1);
  if (temp != WHITE) {
    return false;
  }
  game_play_move(g, 2, 2, BLACK);
  color temp2 = game_get_color(g, 2, 2);
  if (temp2 != BLACK) {
    return false;
  }
  game_play_move(g, 3, 3, EMPTY);
  color temp3 = game_get_color(g, 3, 3);
  if (temp3 != EMPTY) {
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_get_next_square(void) {
  game g;
  g = game_default();
  unsigned int pi_next;
  unsigned int pj_next;
  assert(game_get_next_square(g, 1, 1, DOWN, &pi_next, &pj_next) == true);
  assert(game_get_next_square(g, 1, 1, UP, &pi_next, &pj_next) == true);
  assert(game_get_next_square(g, 1, 1, LEFT, &pi_next, &pj_next) == true);
  assert(game_get_next_square(g, 1, 1, RIGHT, &pi_next, &pj_next) == true);
  assert(game_get_next_square(g, 1, 1, DOWN_LEFT, &pi_next, &pj_next) == true);
  assert(game_get_next_square(g, 1, 1, UP_LEFT, &pi_next, &pj_next) == true);
  assert(game_get_next_square(g, 1, 1, DOWN_RIGHT, &pi_next, &pj_next) == true);
  assert(game_get_next_square(g, 1, 1, UP_RIGHT, &pi_next, &pj_next) == true);
  assert(game_get_next_square(g, 1, 1, HERE, &pi_next, &pj_next) == true);
  assert(game_get_next_square(g, 0, 0, UP, &pi_next, &pj_next) == false);
  assert(game_get_next_square(g, 0, 0, UP_LEFT, &pi_next, &pj_next) == false);
  assert(game_get_next_square(g, 0, 0, UP_RIGHT, &pi_next, &pj_next) == false);
  assert(game_get_next_square(g, 0, 0, DOWN_LEFT, &pi_next, &pj_next) == false);
  assert(game_get_next_square(g, 0, 0, LEFT, &pi_next, &pj_next) == false);
  if (pi_next == pj_next) {
  }
  game_delete(g);
  return true;
}

bool test_game_set_color(void) {
  game g;
  g = game_default();
  game_set_color(g, 1, 1, WHITE);
  color temp = game_get_color(g, 1, 1);
  if (temp != WHITE) {
    return false;
  }
  game_set_color(g, 2, 2, BLACK);
  color temp2 = game_get_color(g, 2, 2);
  if (temp2 != BLACK) {
    return false;
  }
  game_set_color(g, 3, 3, EMPTY);
  color temp3 = game_get_color(g, 3, 3);
  if (temp3 != EMPTY) {
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_delete(void) {
  game g;
  g = game_default();
  game_delete(g);
  return true;
}

bool test_game_print(void) {
  game g;
  g = game_default();
  game_print(g);
  game_delete(g);
  return true;
}

bool test_game_new(void) {
  game g;
  game g2;
  g2 = game_default();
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
  g = game_new(constraints, colors);
  if (game_equal(g, g2)) {
    game_delete(g);
    game_delete(g2);
    return true;
  }
  game_delete(g);
  game_delete(g2);
  return false;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    return EXIT_FAILURE;
  }
  bool result = true;
  if (strcmp("dummy", argv[1]) == 0) {
    result = test_dummy();
  }
  result = true;
  if (strcmp("dummy2", argv[1]) == 0) {
    result = test_dummy2();
  }
  if (strcmp("game_play_move", argv[1]) == 0) {
    result = test_game_play_move();
  }
  if (strcmp("game_get_next_square", argv[1]) == 0) {
    result = test_game_get_next_square();
  }
  if (strcmp("game_set_color", argv[1]) == 0) {
    result = test_game_set_color();
  }
  if (strcmp("game_delete", argv[1]) == 0) {
    result = test_game_delete();
  }
  if (strcmp("game_print", argv[1]) == 0) {
    result = test_game_print();
  }
  if (strcmp("game_new", argv[1]) == 0) {
    result = test_game_new();
  }
  if (result == true) {
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
}
