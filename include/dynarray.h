#ifndef DYNARRAY_H
#define DYNARRAY_H

#include <stdbool.h>
#include <stddef.h>

/* A growable array of ints. Capacity doubles when full. */
typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} DynArray;

/* Initialise an empty array. Returns false on allocation failure. */
bool dynarray_init(DynArray *a);

/* Free memory and reset the array to an empty state. Safe to call twice. */
void dynarray_free(DynArray *a);

/* Append a value. Returns false on allocation failure. */
bool dynarray_push(DynArray *a, int value);

/* Remove the last element and store it in *out (if out != NULL).
 * Returns false if the array is empty. */
bool dynarray_pop(DynArray *a, int *out);

/* Read element at index. Returns false if index is out of range. */
bool dynarray_get(const DynArray *a, size_t index, int *out);

/* Overwrite element at index. Returns false if index is out of range. */
bool dynarray_set(DynArray *a, size_t index, int value);

/* Insert value at index, shifting later elements right.
 * index may equal size (append). Returns false on bad index or OOM. */
bool dynarray_insert(DynArray *a, size_t index, int value);

/* Remove element at index, shifting later elements left. */
bool dynarray_remove(DynArray *a, size_t index);

#endif /* DYNARRAY_H */
