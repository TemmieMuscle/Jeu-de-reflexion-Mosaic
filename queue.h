/**
 * @author aurelien.esnard@u-bordeaux.fr
 * @brief Lightweight implementation of double-ended queue data structure
 * following GLib interface.
 * @details For futher details, please visit :
 * https://developer.gnome.org/glib/stable/glib-Double-ended-Queues.html
 **/

#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

#include "game.h"

//@{
struct queue_s {
  struct element_s *head;
  struct element_s *tail;
  unsigned int length;
};

/* *********************************************************** */

struct element_s {
  int i;
  int j;
  color couleur;
  struct element_s *next;
  struct element_s *prev;
};

typedef struct queue_s queue;
typedef struct element_s element_t;

/** Creates a new queue.*/
queue *queue_new();

/** Adds a new element at the head of the queue. */
void queue_push_head(queue *q, element_t elt);

/* Adds a new element at the tail of the queue. */
void queue_push_tail(queue *q, element_t elt);

/* Removes the first element of the queue and returns its data (or NULL if the
queue is empty). The returned element must be freed manually if it was
dynamically allocated.*/
element_t *queue_pop_head(queue *q);

/* Removes the last element of the queue and returns its data (or NULL if the
queue is empty). The returned element must be freed manually if it was
dynamically allocated. */
element_t queue_pop_tail(queue *q);

/** Returns the number of elements in queue. */
int queue_length(const queue *q);

/** Returns true if the queue is empty. */
bool queue_is_empty(const queue *q);

/** Returns the first element of the queue. */
element_t *queue_peek_head(queue *q);

/** Returns the last element of the queue. */
element_t *queue_peek_tail(queue *q);

/** Removes all the elements in queue. If queue elements contain
 * dynamically-allocated memory, they should be freed first. */
void queue_clear(queue *q);

/** Convenience method, which frees all the memory used by a queue, and calls
 * the provided destroy function on each element in the queue. */
void queue_clear_full(queue *q, void (*destroy)(void *));

/** Frees the memory allocated for the queue. If queue elements contain
dynamically-allocated memory, you should either use queue_free_full() or free
them manually first. */
void queue_free(queue *q);

/** Convenience method, which frees all the memory used by a queue, and calls
the provided destroy function on every element's data. */
void queue_free_full(queue *q, void (*destroy)(void *));

void queue_copy(queue *q1, queue *q2);

void destroy_element(void *data);

//@}

#endif