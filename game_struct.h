#ifndef __STRUCT_H__
#define __STRUCT_H__

#include "game.h"
#include "game_ext.h"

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