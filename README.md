# c-data-structures

![CI](https://github.com/Abhinandhsajeev/c-data-structures/actions/workflows/ci.yml/badge.svg)

Small, tested implementations of core data structures in plain C11, built to
practise manual memory management, clean APIs, and automated testing.

## What's inside

| Structure | File | Highlights |
|---|---|---|
| Dynamic array (`DynArray`) | `src/dynarray.c` | Doubling growth, `realloc` failure handled safely, insert/remove with `memmove` |
| Singly linked list (`LinkedList`) | `src/linked_list.c` | O(1) `push_front`, pointer-to-pointer removal, in-place reverse |

## Build and test

Requires CMake 3.10+ and a C compiler (gcc or clang).

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Run with AddressSanitizer and UndefinedBehaviorSanitizer (catches leaks,
out-of-bounds access and undefined behaviour):

```bash
cmake -S . -B build-san -DSANITIZE=ON
cmake --build build-san
ctest --test-dir build-san --output-on-failure
```

Check for leaks with valgrind (Linux):

```bash
valgrind --leak-check=full ./build/test_dynarray
```

## Example

```c
#include "dynarray.h"

DynArray a;
dynarray_init(&a);
dynarray_push(&a, 10);
dynarray_push(&a, 20);

int v;
dynarray_get(&a, 1, &v);   /* v == 20 */
dynarray_free(&a);
```

## Design notes

- Every function that can fail returns `bool`; callers decide how to react.
- On `realloc` failure the original buffer is kept, so no memory is lost.
- Functions accept `NULL` pointers defensively instead of crashing.
- CI builds with gcc and clang, with sanitizers on, on every push.

## Roadmap

- [ ] Hash table with separate chaining
- [ ] Binary min-heap
- [ ] Generic versions using `void *` and element size
- [ ] Doubly linked list

## What I learned

(Fill this in as you go: for example, why `realloc` must not overwrite the
original pointer directly, and how the pointer-to-pointer trick removes the
special case for the list head.)

## License

MIT
