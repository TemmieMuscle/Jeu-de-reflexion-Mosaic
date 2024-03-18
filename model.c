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
  SDL_Texture* background;  //Texture of the background
  SDL_Texture* white;   //Texture of whitesquareof the game
  SDL_Texture* black;   //Texture of black square of the game
  game gameInstance;    //Game use in the app
  SDL_Rect* rectArray;    //Array of Rect, where each rect represent onesquareof the game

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

  //Link manually created the env (temp)
  env->gameInstance=game_new_empty_ext(3,3,false,FULL);
  game_play_move(env->gameInstance,2,2,BLACK);

  //Get the game size
  int wGame=game_nb_cols(env->gameInstance);
  int hGame=game_nb_rows(env->gameInstance);

  //Allocate Rect array
  env->rectArray=malloc(wGame*hGame*sizeof(SDL_Rect));
  if(env->rectArray==NULL){
    free(env);
    fprintf(stderr,"SDL_Rect array malloc error\n");
    exit(EXIT_FAILURE);
  }

  //Get the windows siez
  int w, h;
  SDL_GetWindowSize(win, &w, &h);
  
  //Calcul paddings
  int hPadding=h*0.3;
  int wPadding=hPadding/2;
  
  //Calcul Rect size and initial position depending of the game/windows size
  int x=wPadding;
  int y=hPadding;
  int wRect=(w-2*wPadding)/wGame;
  int hRect=(h-hPadding)/hGame;
  if(wRect<hRect){
    hRect=wRect;
    wPadding=(w-(hGame*wRect))/2;
    x=wPadding;
  }
  else{
    wRect=hRect;
  }

  //Initialze each Rect, giving him his position and size
  for(int i=0;i<wGame*hGame;i++){
    env->rectArray[i].h=hRect;
    env->rectArray[i].w=wRect;
    env->rectArray[i].x=x;
    env->rectArray[i].y=y;
    if((i+1)%wGame==0){
      x=wPadding;
      y+=wRect;
    }
    else{
      x+=hRect;
    }
  }

  return env;
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) { /* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */
  //Get the game size
  int wGame=game_nb_cols(env->gameInstance);
  int hGame=game_nb_rows(env->gameInstance);

  //Render the Background
  SDL_RenderCopy(ren, env->background, NULL, NULL);
  
  //Browse the game and render each of his square in his Rect, depending of his color/number
  for(int x=0;x<wGame;x++){
    for(int y=0;y<hGame;y++){
      int i=x*wGame+y;
      switch (game_get_color(env->gameInstance,y,x)){
        case WHITE:
          SDL_RenderCopy(ren, env->white, NULL, &(env->rectArray[i]));
          break;
        case BLACK:
          SDL_RenderCopy(ren, env->black, NULL, &(env->rectArray[i]));
          break;
        case EMPTY:
          SDL_RenderCopy(ren, env->white, NULL, &(env->rectArray[i]));
          break;
      }
    }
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
  free(env->rectArray);
  free(env);
}

/* **************************************************************** */
