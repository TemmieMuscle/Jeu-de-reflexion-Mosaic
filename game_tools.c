#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_tools.h"

game game_load(char *filename);

void game_save(cgame g, char *filename);
