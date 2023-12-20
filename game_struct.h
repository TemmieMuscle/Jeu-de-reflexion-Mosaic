#ifndef __STRUCT_H__
#define __STRUCT_H__

#include "game.h"
#include "game_ext.h"

typedef struct {
  int i;
  int j;
  color couleur;
} UndoRedoElement;

typedef struct {
    UndoRedoElement *elements;
    int top;
    int capacity;
} UndoRedoStack;

struct game_s {
  constraint *constraints;
  color *colors;
  UndoRedoStack *undo;
  UndoRedoStack *redo;
  bool isWrapping;
  neighbourhood neighbourhoodType;
  uint nbRows;
  uint nbCols;
};


#endif /*STRUCT_H*/