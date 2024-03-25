// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "model.h"
#include "game.h"
#include "game_struct.h"
#include "game_ext.h"
#include "game_aux.h"
#include "game_tools.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>  // required to load transparent texture from PNG
#include <SDL2/SDL_ttf.h>  // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define FONT "../res/arial.ttf"
#define FONTSIZE 196
#define BACKGROUND "../res/background.png"
#define CASEWHITE "../res/white.png"
#define CASEBLACK "../res/black.png"
#define CASEEMPTY "../res/empty.jpeg"

#define NB_BUTTON 5

/* **************************************************************** */

struct Env_t {
  /* PUT YOUR VARIABLES HERE */
  SDL_Texture* background;  //Texture of the background
  SDL_Texture* white;   //Texture of whitesquareof the game
  SDL_Texture* black;   //Texture of black square of the game
  SDL_Texture* empty;   //Texture of black square of the game
  game gameInstance;    //Game use in the app
  SDL_Rect* rectArray;    //Array of Rect, where each rect represent onesquareof the game
  SDL_Rect* buttonArray; // Undo/Redo/Restart/Save/Solve
  char* filePath; //Path to the file of loaded game or NULL if default
};

void freeEnv(Env *env, char* message){
  fprintf(stderr,"%s",message);
  game_delete(env->gameInstance);
  free(env->rectArray);
  free(env->filePath);
  free(env->buttonArray);
  free(env);
  exit(EXIT_FAILURE);
}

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

  env->empty = IMG_LoadTexture(ren, CASEEMPTY);
  if (!env->white) ERROR("IMG_LoadTexture: %s\n", CASEEMPTY);

  //Link loaded or default game to env, with game file path or NULL if default game used
  game g;
  if (argc == 2) {
    g = game_load(argv[1]);
    if (g == NULL) {
      freeEnv(env,"Erreur en chargeant le fichier game");
    }
    env->filePath=malloc(strlen(argv[1])*sizeof(char));
    strcpy(env->filePath,argv[1]);
  } 
  else {
    g = game_default();
    env->filePath=NULL;
  }

  env->gameInstance=g;
  game_play_move(env->gameInstance,2,2,BLACK);

  //Get the game size
  int wGame=game_nb_cols(env->gameInstance);
  int hGame=game_nb_rows(env->gameInstance);

  //Allocate Rect array
  env->rectArray=malloc(wGame*hGame*sizeof(SDL_Rect));
  if(env->rectArray==NULL){
    freeEnv(env,"SDL_Rect game array array malloc error\n");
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

  //Initialze each game Rect, giving him his position and size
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

  //Allocate Button array
  env->buttonArray=malloc(NB_BUTTON*sizeof(SDL_Rect));
  if(env->buttonArray==NULL){
    freeEnv(env,"SDL_Rect button array malloc error\n");
  }
  
  //Initialze each button Rect, giving him his position and size
  wPadding=w/(1+(NB_BUTTON*2));
  x=wPadding;
  y=h*0.1;
  for(int i=0;i<NB_BUTTON;i++){
    env->buttonArray[i].h=wPadding;
    env->buttonArray[i].w=wPadding;
    env->buttonArray[i].x=x;
    env->buttonArray[i].y=y;
    x+=wPadding*2;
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
  
  /* init text texture using Arial font */
  SDL_Color w_color = {255, 255, 255, 255}; /* white color in RGBA */
  SDL_Color g_color = {0, 255, 0, 255}; /* green color in RGBA */
  SDL_Color r_color = {255, 0, 0, 255}; /* red color in RGBA */
  TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE);
  if (!font) ERROR("TTF_OpenFont: %s\n", FONT);
  TTF_SetFontStyle(font, TTF_STYLE_BOLD);  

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
          SDL_RenderCopy(ren, env->empty, NULL, &(env->rectArray[i]));
          break;
      }
      int constraint=game_get_constraint(env->gameInstance,x,y);
      if(constraint>=0){
          char str[20];
          sprintf(str, "%d", constraint);
          SDL_Surface* surf;
        if(game_get_status(env->gameInstance, y, x)==SATISFIED){
          surf = TTF_RenderText_Blended(font, str, g_color);  // blended rendering for ultra nice text
        }
        else if(game_get_status(env->gameInstance, y, x)==UNSATISFIED){
          surf = TTF_RenderText_Blended(font, str, w_color);  // blended rendering for ultra nice text
        }else{
          surf = TTF_RenderText_Blended(font, str, r_color);  // blended rendering for ultra nice text
        }
          SDL_RenderCopy(ren, SDL_CreateTextureFromSurface(ren, surf), NULL, &(env->rectArray[i]));
          SDL_FreeSurface(surf);
      }
    }
  }
  TTF_CloseFont(font);

  //Render button rect array
  for(int i=0;i<NB_BUTTON;i++){
      SDL_RenderCopy(ren, env->white, NULL, &(env->buttonArray[i]));
  }
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  
  //Get the game size
  int wGame=game_nb_cols(env->gameInstance);
  int hGame=game_nb_rows(env->gameInstance);

  switch(e->type){
    case(SDL_QUIT):
      return true;
      break;

    case(SDL_MOUSEBUTTONDOWN):
      SDL_Point mouse;
      SDL_GetMouseState(&mouse.x, &mouse.y);
      for(int x=0;x<wGame;x++){
        for(int y=0;y<hGame;y++){
          int i=x*wGame+y;
          if(SDL_PointInRect(&mouse, &(env->rectArray[i]))==true){
            switch (e->button.button) {
            case SDL_BUTTON_LEFT:
              game_play_move(env->gameInstance,y,x,BLACK);
              break;
            
            case SDL_BUTTON_RIGHT:
              game_play_move(env->gameInstance,y,x,WHITE);
              break;
            }
          }
        }
      }  
    }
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
  free(env->buttonArray);
  free(env);
}

/* **************************************************************** */