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

    if (file->fin == NULL) {
        file->debut = file->fin = temp;
        return;
    }

    file->fin->suivant = temp;
    file->fin = temp;
}

// Defiler un élément de la file
void defiler(struct File* file) {
    if (file->debut == NULL) {
        return;
    }

    struct NoeudFile* temp = file->debut;
    file->debut = file->debut->suivant;

    if (file->debut == NULL) {
        file->fin = NULL;
    }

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
