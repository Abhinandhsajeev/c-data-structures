#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

/* A singly linked list of ints with O(1) push_front. */
typedef struct {
    Node *head;
    size_t size;
} LinkedList;

void list_init(LinkedList *l);

/* Free all nodes and reset to empty. */
void list_free(LinkedList *l);

/* Insert at the front. Returns false on allocation failure. */
bool list_push_front(LinkedList *l, int value);

/* Insert at the back (O(n)). Returns false on allocation failure. */
bool list_push_back(LinkedList *l, int value);

/* Remove the front element into *out (if non-NULL). False if empty. */
bool list_pop_front(LinkedList *l, int *out);

/* Remove the first node holding value. Returns true if one was removed. */
bool list_remove(LinkedList *l, int value);

/* Return true if value is in the list. */
bool list_contains(const LinkedList *l, int value);

/* Reverse the list in place. */
void list_reverse(LinkedList *l);

#endif /* LINKED_LIST_H */
