#ifndef __STRUCT_H__
#define __STRUCT_H__

#include "game.h"
#include "game_ext.h"

typedef struct {
  int i;
  int j;
  color couleur;
} undo_s;

typedef struct {
  int i;
  int j;
  color couleur;
} redo_s;

struct game_s {
  constraint *constraints;
  color *colors;
  undo_s undo;
  redo_s redo;
  bool isWrapping;
  neighbourhood neighbourhoodType;
  uint nbRows;
  uint nbCols;
};


#endif /*STRUCT_H*/