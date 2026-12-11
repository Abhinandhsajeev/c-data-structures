#include "linked_list.h"

#include <stdlib.h>

void list_init(LinkedList *l) {
    if (l == NULL) {
        return;
    }
    l->head = NULL;
    l->size = 0;
}

void list_free(LinkedList *l) {
    if (l == NULL) {
        return;
    }
    Node *cur = l->head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    l->head = NULL;
    l->size = 0;
}

static Node *new_node(int value) {
    Node *n = malloc(sizeof *n);
    if (n != NULL) {
        n->value = value;
        n->next = NULL;
    }
    return n;
}

bool list_push_front(LinkedList *l, int value) {
    if (l == NULL) {
        return false;
    }
    Node *n = new_node(value);
    if (n == NULL) {
        return false;
    }
    n->next = l->head;
    l->head = n;
    l->size++;
    return true;
}

bool list_push_back(LinkedList *l, int value) {
    if (l == NULL) {
        return false;
    }
    Node *n = new_node(value);
    if (n == NULL) {
        return false;
    }
    if (l->head == NULL) {
        l->head = n;
    } else {
        Node *cur = l->head;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = n;
    }
    l->size++;
    return true;
}

bool list_pop_front(LinkedList *l, int *out) {
    if (l == NULL || l->head == NULL) {
        return false;
    }
    Node *n = l->head;
    if (out != NULL) {
        *out = n->value;
    }
    l->head = n->next;
    free(n);
    l->size--;
    return true;
}

bool list_remove(LinkedList *l, int value) {
    if (l == NULL) {
        return false;
    }
    /* pointer-to-pointer walk: no special case for the head */
    Node **link = &l->head;
    while (*link != NULL) {
        if ((*link)->value == value) {
            Node *dead = *link;
            *link = dead->next;
            free(dead);
            l->size--;
            return true;
        }
        link = &(*link)->next;
    }
    return false;
}

bool list_contains(const LinkedList *l, int value) {
    if (l == NULL) {
        return false;
    }
    for (const Node *cur = l->head; cur != NULL; cur = cur->next) {
        if (cur->value == value) {
            return true;
        }
    }
    return false;
}

void list_reverse(LinkedList *l) {
    if (l == NULL) {
        return;
    }
    Node *prev = NULL;
    Node *cur = l->head;
    while (cur != NULL) {
        Node *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    l->head = prev;
}
