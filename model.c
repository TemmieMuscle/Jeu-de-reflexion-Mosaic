// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "model.h"
#include "game.h"
#include "game_struct.h"
#include "game_ext.h"
#include "game_aux.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>  // required to load transparent texture from PNG
#include <SDL2/SDL_ttf.h>  // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define BACKGROUND "../res/background.png"
#define CASEWHITE "../res/white.png"
#define CASEBLACK "../res/black.png"

/* **************************************************************** */

struct Env_t {
  /* PUT YOUR VARIABLES HERE */
  SDL_Texture* background;
  SDL_Texture* white;
  SDL_Texture* black;
  game gameInstance;

};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));

  /* PUT YOUR CODE HERE TO INIT TEXTURES, ... */

  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

  env->white = IMG_LoadTexture(ren, CASEWHITE);
  if (!env->white) ERROR("IMG_LoadTexture: %s\n", CASEWHITE);

  env->black = IMG_LoadTexture(ren, CASEBLACK);
  if (!env->black) ERROR("IMG_LoadTexture: %s\n", CASEBLACK);

  env->gameInstance=game_new_empty_ext(7,4,false,FULL);
  game_play_move(env->gameInstance,0,0,BLACK);

  return env;
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) { /* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */
  //Get windows size
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  //Get the game size
  int wGame=game_nb_cols(env->gameInstance);
  int hGame=game_nb_rows(env->gameInstance);  
  
  //Calcul paddings
  int hPadding=h*0.3;
  int wPadding=hPadding/2;

  //Render the Background
  SDL_RenderCopy(ren, env->background, NULL, NULL);
  
  //Create a rectangle that will contains each case of the game
  //Initial width/height and initial position will depend of the game and windows size
  SDL_Rect rect;
  rect.x=wPadding;
  rect.y=hPadding;
  rect.w=(w-2*wPadding)/wGame;
  rect.h=(h-hPadding)/hGame;
  if(rect.w<rect.h){
    rect.h=rect.w;
    wPadding=(w-(hGame*rect.w))/2;
    rect.x=wPadding;
  }
  else{
    rect.w=rect.h;
  }

  //Browse the game and render each of his case depending of his color
  for(int x=0;x<wGame;x++){
    for(int y=0;y<hGame;y++){
      switch (game_get_color(env->gameInstance,y,x)){
        case WHITE:
          SDL_RenderCopy(ren, env->white, NULL, &rect);
          break;
        case BLACK:
          SDL_RenderCopy(ren, env->black, NULL, &rect);
          break;
        case EMPTY:
          SDL_RenderCopy(ren, env->white, NULL, &rect);
          break;
      }
      rect.x+=rect.h;
    }
    rect.x=wPadding;
    rect.y+=rect.w;
  }
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  if (e->type == SDL_QUIT) {
    return true;
  }

  /* PUT YOUR CODE HERE TO PROCESS EVENTS */

  return false;
}

/* **************************************************************** */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  /* PUT YOUR CODE HERE TO CLEAN MEMORY */
  SDL_DestroyTexture(env->background);
  SDL_DestroyTexture(env->white);
  SDL_DestroyTexture(env->black);
  game_delete(env->gameInstance);
  free(env);
}

/* **************************************************************** */
