#ifndef STACK_H
#define STACK_H

#include "game_struct.h"

typedef struct NoeudPile {
    int donnee;
    struct NoeudPile* suivant;
} NoeudPile;

typedef struct {
    NoeudPile* sommet;
} Pile;

Pile* initPile();
void empiler(Pile* pile, int donnee);
void depiler(Pile* pile);
int sommet(Pile* pile);

void initUndoRedoStack(UndoRedoStack *stack, int capacity);
int isEmpty(UndoRedoStack *stack);
int isFull(UndoRedoStack *stack);
void pushUndoRedo(UndoRedoStack *stack, int i, int j, color couleur);
void popUndoRedo(UndoRedoStack *stack);
void destroyUndoRedoStack(UndoRedoStack *stack);

#endif /* STACK_H */
