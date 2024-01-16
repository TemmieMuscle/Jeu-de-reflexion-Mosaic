#ifndef __STRUCT_H__
#define __STRUCT_H__

#include "game.h"
#include "game_ext.h"
#include "queue.h"

struct game_s {
  constraint *constraints;
  color *colors;
  queue *undo;
  queue *redo;
  bool isWrapping;
  neighbourhood neighbourhoodType;
  uint nbRows;
  uint nbCols;
};

typedef struct element{
  int i;
  int j;
  color couleur;
} element;

#endif /*STRUCT_H*/