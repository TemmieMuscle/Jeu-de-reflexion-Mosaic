#include <stdio.h>
#include <stdlib.h>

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
        return; // Pile vide, rien à dépiler
    }

    NoeudPile* temp = pile->sommet;
    pile->sommet = pile->sommet->suivant;
    free(temp);
}

// Fonction pour accéder à l'élément en sommet de la pile sans le dépiler
int sommet(Pile* pile) {
    if (pile->sommet == NULL) {
        return -1; // Pile vide, pas d'élément en sommet
    }
    return pile->sommet->donnee;
}

// Exemple d'utilisation
int main() {
    // Initialisation de la pile
    Pile* maPile = initPile();

    // Exemples d'ajout d'éléments à la pile
    empiler(maPile, 10);
    empiler(maPile, 20);
    empiler(maPile, 30);

    // Exemple de dépilement d'élément de la pile
    depiler(maPile);

    // Exemple d'accès à l'élément en sommet de la pile sans le dépiler
    int sommetPile = sommet(maPile);
    printf("Element en sommet de la pile : %d\n", sommetPile);

    return 0;
}
