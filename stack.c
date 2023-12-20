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
  if (pile == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }
  pile->sommet = NULL;
  return pile;
}

// Fonction pour empiler un élément dans la pile
void empiler(Pile* pile, int donnee) {
  if (pile == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }
  NoeudPile* nouveauNoeud = (NoeudPile*)malloc(sizeof(NoeudPile));
  if (nouveauNoeud == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }
  nouveauNoeud->donnee = donnee;
  nouveauNoeud->suivant = pile->sommet;
  pile->sommet = nouveauNoeud;
}

// Fonction pour dépiler un élément de la pile
void depiler(Pile* pile) {
  if (pile == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }
  if (pile->sommet == NULL) {
    return;
  }

  NoeudPile* temp = pile->sommet;
  pile->sommet = pile->sommet->suivant;
  free(temp);
}

// Fonction pour accéder à l'élément en sommet de la pile sans le dépiler
int sommet(Pile* pile) {
  if (pile == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }
  if (pile->sommet == NULL) {
    return -1;
  }
  return pile->sommet->donnee;
}

// Fonction pour initialiser une pile Undo ou Redo
void initUndoRedoStack(UndoRedoStack* stack, int capacity) {
  if (stack == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }
  if (capacity < 0) {
    fprintf(stderr, "Capacité négative");
    exit(EXIT_FAILURE);
  }
  stack->capacity = capacity;
  stack->top = -1;
  stack->elements =
      (UndoRedoElement*)malloc(capacity * sizeof(UndoRedoElement));
  if (stack->elements == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }
}

// Fonction pour vérifier si la pile Undo ou Redo est vide
int isEmpty(UndoRedoStack* stack) {
  if (stack == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }
  return stack->top == -1;
}

// Fonction pour vérifier si la pile Undo ou Redo est pleine
int isFull(UndoRedoStack* stack) {
  if (stack == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }
  return stack->top == stack->capacity - 1;
}

// Fonction pour empiler un élément dans la pile Undo ou Redo
void pushUndoRedo(UndoRedoStack* stack, int i, int j, color couleur) {
  if (stack == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }
  if (isFull(stack)) {
    return;
  }
  UndoRedoElement element = {i, j, couleur};
  stack->elements[++stack->top] = element;
}

// Fonction pour dépiler un élément de la pile Undo ou Redo
void popUndoRedo(UndoRedoStack* stack) {
  if (stack == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }
  if (isEmpty(stack)) {
    return;
  }
  --stack->top;
}

// Fonction pour libérer la mémoire allouée pour la pile Undo ou Redo
void destroyUndoRedoStack(UndoRedoStack* stack) {
  if (stack == NULL) {
    fprintf(stderr, "Pointeur NULL passé en argument");
    exit(EXIT_FAILURE);
  }

  while (!isEmpty(stack)) {
    UndoRedoElement* element = &stack->elements[stack->top];
    free(element);
    popUndoRedo(stack);
  }

  free(stack->elements);
  free(stack);
}
