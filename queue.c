#include <stdio.h>
#include <stdlib.h>

// Structure pour représenter un élément de la file
struct NoeudFile {
    int donnee;
    struct NoeudFile* suivant;
};

// Structure pour représenter la file
struct File {
    struct NoeudFile* debut;
    struct NoeudFile* fin;
};

// Créer un nouveau nœud dans la file
struct NoeudFile* nouveauNoeud(int donnee) {
    struct NoeudFile* temp = (struct NoeudFile*)malloc(sizeof(struct NoeudFile));
    temp->donnee = donnee;
    temp->suivant = NULL;
    return temp;
}

// Créer une file vide
struct File* creerFile() {
    struct File* file = (struct File*)malloc(sizeof(struct File));
    file->debut = file->fin = NULL;
    return file;
}

// Enfiler un élément dans la file
void enfiler(struct File* file, int donnee) {
    struct NoeudFile* temp = nouveauNoeud(donnee);

    // Si la file est vide, le nouvel élément est à la fois le début et la fin
    if (file->fin == NULL) {
        file->debut = file->fin = temp;
        return;
    }

    // Ajout du nouvel élément à la fin de la file et mise à jour de la fin
    file->fin->suivant = temp;
    file->fin = temp;
}

// Defiler un élément de la file
void defiler(struct File* file) {
    // Si la file est vide, rien à défiler
    if (file->debut == NULL) {
        return;
    }

    // Stockage temporaire du début et déplacement du début vers l'élément suivant
    struct NoeudFile* temp = file->debut;
    file->debut = file->debut->suivant;

    // Si le début devient NULL, la fin doit aussi devenir NULL car il n'y a plus d'éléments dans la file
    if (file->debut == NULL) {
        file->fin = NULL;
    }

    // Libération de la mémoire du nœud défilé
    free(temp);
}

// Exemple d'utilisation
int main() {
    struct File* file = creerFile();

    enfiler(file, 10);
    enfiler(file, 20);
    enfiler(file, 30);

    defiler(file);
    printf("Element en tête de la file: %d\n", file->debut->donnee);

    return 0;
}
