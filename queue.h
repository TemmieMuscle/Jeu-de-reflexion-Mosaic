#ifndef QUEUE_H
#define QUEUE_H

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

struct NoeudFile* nouveauNoeud(int donnee);
struct File* creerFile();
void enfiler(struct File* file, int donnee);
void defiler(struct File* file);

#endif /* QUEUE_H */
