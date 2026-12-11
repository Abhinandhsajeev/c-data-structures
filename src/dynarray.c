#include "dynarray.h"

#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 4

bool dynarray_init(DynArray *a) {
    if (a == NULL) {
        return false;
    }
    a->data = malloc(INITIAL_CAPACITY * sizeof *a->data);
    if (a->data == NULL) {
        a->size = 0;
        a->capacity = 0;
        return false;
    }
    a->size = 0;
    a->capacity = INITIAL_CAPACITY;
    return true;
}

void dynarray_free(DynArray *a) {
    if (a == NULL) {
        return;
    }
    free(a->data);
    a->data = NULL;
    a->size = 0;
    a->capacity = 0;
}

/* Make room for at least one more element. */
static bool grow_if_full(DynArray *a) {
    if (a->size < a->capacity) {
        return true;
    }
    size_t new_capacity = a->capacity == 0 ? INITIAL_CAPACITY : a->capacity * 2;
    int *new_data = realloc(a->data, new_capacity * sizeof *new_data);
    if (new_data == NULL) {
        return false; /* old buffer is still valid and still owned by us */
    }
    a->data = new_data;
    a->capacity = new_capacity;
    return true;
}

bool dynarray_push(DynArray *a, int value) {
    if (a == NULL || !grow_if_full(a)) {
        return false;
    }
    a->data[a->size++] = value;
    return true;
}

bool dynarray_pop(DynArray *a, int *out) {
    if (a == NULL || a->size == 0) {
        return false;
    }
    a->size--;
    if (out != NULL) {
        *out = a->data[a->size];
    }
    return true;
}

bool dynarray_get(const DynArray *a, size_t index, int *out) {
    if (a == NULL || out == NULL || index >= a->size) {
        return false;
    }
    *out = a->data[index];
    return true;
}

bool dynarray_set(DynArray *a, size_t index, int value) {
    if (a == NULL || index >= a->size) {
        return false;
    }
    a->data[index] = value;
    return true;
}

bool dynarray_insert(DynArray *a, size_t index, int value) {
    if (a == NULL || index > a->size || !grow_if_full(a)) {
        return false;
    }
    memmove(&a->data[index + 1], &a->data[index],
            (a->size - index) * sizeof *a->data);
    a->data[index] = value;
    a->size++;
    return true;
}

bool dynarray_remove(DynArray *a, size_t index) {
    if (a == NULL || index >= a->size) {
        return false;
    }
    memmove(&a->data[index], &a->data[index + 1],
            (a->size - index - 1) * sizeof *a->data);
    a->size--;
    return true;
}
