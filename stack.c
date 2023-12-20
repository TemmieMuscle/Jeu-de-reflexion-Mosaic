#include <stdio.h>
#include <stdlib.h>
#include "game_struct.h"

// Structure pour représenter un élément dans la pile
typedef struct NoeudPile {
    int donnee;
    struct NoeudPile* suivant;
} NoeudPile;

// Structure pour représenter la pile
typedef struct {
    NoeudPile* sommet;
} Pile;

// Fonction pour initialiser une pile vide
Pile* initPile() {
    Pile* pile = (Pile*)malloc(sizeof(Pile));
    pile->sommet = NULL;
    return pile;
}

// Fonction pour empiler un élément dans la pile
void empiler(Pile* pile, int donnee) {
    NoeudPile* nouveauNoeud = (NoeudPile*)malloc(sizeof(NoeudPile));
    nouveauNoeud->donnee = donnee;
    nouveauNoeud->suivant = pile->sommet;
    pile->sommet = nouveauNoeud;
}

// Fonction pour dépiler un élément de la pile
void depiler(Pile* pile) {
    if (pile->sommet == NULL) {
        return;
    }

    NoeudPile* temp = pile->sommet;
    pile->sommet = pile->sommet->suivant;
    free(temp);
}

// Fonction pour accéder à l'élément en sommet de la pile sans le dépiler
int sommet(Pile* pile) {
    if (pile->sommet == NULL) {
        return -1;
    }
    return pile->sommet->donnee;
}

// Fonction pour initialiser une pile Undo ou Redo
void initUndoRedoStack(UndoRedoStack *stack, int capacity) {
    stack->capacity = capacity;
    stack->top = -1;
    stack->elements = (UndoRedoElement *)malloc(capacity * sizeof(UndoRedoElement));
}

// Fonction pour vérifier si la pile Undo ou Redo est vide
int isEmpty(UndoRedoStack *stack) {
    return stack->top == -1;
}

// Fonction pour vérifier si la pile Undo ou Redo est pleine
int isFull(UndoRedoStack *stack) {
    return stack->top == stack->capacity - 1;
}

// Fonction pour empiler un élément dans la pile Undo ou Redo
void pushUndoRedo(UndoRedoStack *stack, int i, int j, color couleur) {
    if (isFull(stack)) {
        return;
    }
    UndoRedoElement element = {i, j, couleur};
    stack->elements[++stack->top] = element;
}

// Fonction pour dépiler un élément de la pile Undo ou Redo
void popUndoRedo(UndoRedoStack *stack) {
    if (isEmpty(stack)) {
        return;
    }
    --stack->top;
}

// Fonction pour libérer la mémoire allouée pour la pile Undo ou Redo
void destroyUndoRedoStack(UndoRedoStack *stack) {
    free(stack->elements);
    stack->elements = NULL; // Assure que le pointeur est nul après la libération de la mémoire
    stack->top = -1;
    stack->capacity = 0;
}
