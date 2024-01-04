#include "queue.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"

/* *********************************************************** */

/* *********************************************************** */

typedef struct element_s element_t;

/* *********************************************************** */

queue *queue_new() {
  queue *q = malloc(sizeof(queue));
  assert(q);
  q->length = 0;
  q->tail = q->head = NULL;
  return q;
}

/* *********************************************************** */

void queue_push_head(queue *q, element_t elt) {
  assert(q);
  element_t *e = malloc(sizeof(element_t));
  assert(e);
  e->i = elt.i;
  e->j = elt.j;
  e->couleur = elt.couleur;
  e->prev = NULL;
  e->next = q->head;
  if (q->head) q->head->prev = e;
  q->head = e;
  if (!q->tail) q->tail = e;
  q->length++;
}

/* *********************************************************** */

void queue_push_tail(queue *q, element_t elt) {
  assert(q);
  element_t *e = malloc(sizeof(element_t));
  assert(e);
  e->i = elt.i;
  e->j = elt.j;
  e->couleur = elt.couleur;
  e->prev = q->tail;
  e->next = NULL;
  if (q->tail) q->tail->next = e;
  q->tail = e;
  if (!q->head) q->head = e;
  q->length++;
}

/* *********************************************************** */

element_t *queue_pop_head(queue *q) {
  assert(q);
  assert(q->length > 0);

  if (!q->head) {
    fprintf(stderr, "Liste vide");
    exit(EXIT_SUCCESS);
  }

  element_t *values = malloc(
      sizeof(element_t));  // Alloue de la mémoire pour stocker les valeurs
  if (!values) {
    // Gestion de l'échec de l'allocation mémoire
    fprintf(stderr, "Erreur d'allocation mémoire");
    exit(EXIT_SUCCESS);
  }

  // Stocke les valeurs de q->head dans la structure pointée par values
  values->i = q->head->i;
  values->j = q->head->j;
  values->couleur = q->head->couleur;

  element_t *next = q->head->next;
  if (next) {
    next->prev = NULL;
  }
  free(q->head);
  q->head = next;
  q->length--;
  if (!q->head) {
    q->tail = NULL;  // Liste vide
  }

  return values;  // Retourne un pointeur vers la structure contenant les
                  // valeurs
}

/* *********************************************************** */

element_t queue_pop_tail(queue *q) {
  assert(q);
  assert(q->length > 0);

  element_t values;
  if (!q->tail) {
    fprintf(stderr, "Liste vide");
    exit(EXIT_SUCCESS);
  }

  values.i = q->tail->i;
  values.j = q->tail->j;
  values.couleur = q->tail->couleur;

  element_t *prev = q->tail->prev;
  if (prev) {
    prev->next = NULL;
  }
  free(q->tail);
  q->tail = prev;
  q->length--;
  if (!q->tail) {
    q->head = NULL;  // Liste vide
  }

  return values;
}

/* *********************************************************** */

int queue_length(const queue *q) {
  assert(q);
  return q->length;
}

/* *********************************************************** */

bool queue_is_empty(const queue *q) {
  assert(q);
  return (q->length == 0);
}

/* *********************************************************** */

element_t *queue_peek_head(queue *q) {
  assert(q);
  assert(q->head);
  return q->head;
}

/* *********************************************************** */

element_t *queue_peek_tail(queue *q) {
  assert(q);
  assert(q->tail);
  return q->tail;
}

/* *********************************************************** */

void queue_clear(queue *q) {
  if (q == NULL) {
        return;
    }
  element_t *e = q->head;
  while (e) {
    element_t *tmp = e;
    e = e->next;
    free(tmp);
  }
  q->head = NULL;
  q->tail = NULL;
  q->length = 0;
}

/* *********************************************************** */

void queue_clear_full(queue *q, void (*destroy)(void *)) {
  if (q == NULL) {
        return;
    }
  element_t *e = q->head;
  while (e) {
    element_t *tmp = e;
    if (destroy) destroy(e);
    e = e->next;
    free(e->next->prev);
    free(tmp);
  }
  q->head = NULL;
  q->tail = NULL;
  q->length = 0;
}

/* *********************************************************** */

void queue_free(queue *q) {
  if (q == NULL) {
        return;
    }
  queue_clear(q);
  free(q);
}

/* *********************************************************** */

void queue_free_full(queue *q, void (*destroy)(void *)) {
  if (q == NULL) {
        return;
    }
  queue_clear_full(q, destroy);
  free(q);
}

/* *********************************************************** */

void queue_copy(queue *q1, queue *q2) {
  if (q1 == NULL || q2 == NULL) {
    fprintf(stderr, "Au moins une des files est inexistante");
    exit(EXIT_SUCCESS);
  }
  q2->head = q1->head;
  q2->tail = q1->tail;
  q2->length = queue_length(q1);
}