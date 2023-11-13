#include <stdbool.h>
<<<<<<< HEAD
#include "game.h"
=======
#include <game.h>

struct game_s{
    game g;
    bool won;
}
>>>>>>> 0f62fc553c7130f2cd39bb926821253d4200b9a2

game game_new (constraint *constraints, color *colors){}
 
game game_new_empty (void){}
 
game game_copy (cgame g){}
 
bool game_equal (cgame g1, cgame g2){}
 
void game_delete (game g){}
 
void game_set_constraint (game g, uint i, uint j, constraint n){}
 
void game_set_color (game g, uint i, uint j, color c){}
 
constraint game_get_constraint (cgame g, uint i, uint j){}
 
color game_get_color (cgame g, uint i, uint j){}
 
bool game_get_next_square (cgame g, uint i, uint j, direction dir, uint *pi_next, uint *pj_next){}
 
status game_get_status (cgame g, uint i, uint j){}
 
int game_nb_neighbors (cgame g, uint i, uint j, color c){}
 
void game_play_move (game g, uint i, uint j, color c){}
 
bool game_won (cgame g){}
 
void game_restart (game g){}
