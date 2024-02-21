#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"
#include "queue.h"

int main(int argc, char *argv[]) {
  if (argc < 3 || argc > 4) {
    fprintf(stderr, "Wrong number of parameter\n");
    return EXIT_FAILURE;
  }
  else{
    if(argv[1][0] == '-' && argv[1][1] == 's'){
      game g = game_load(argv[2]);
      if(argc == 4){
        game_solve(g);
        game_save(g, argv[3]);
      }else{
        printf("%d", game_solve(g));
        printf("\n");
        game_print(g);      
        printf("\n");        
      }
      return EXIT_FAILURE;
    }else if(argv[1][0] == '-' && argv[1][1] == 'c'){
      game g = game_load(argv[2]);
      if(argc == 4){
        FILE* fichier = fopen(argv[3],"w");
        fprintf(fichier, "%d",game_nb_solutions(g) );
        fclose(fichier);
      } 
      else{
        printf("%d", game_nb_solutions(g));
        printf("\n");        
      }
      return EXIT_FAILURE;
    }
  }

}