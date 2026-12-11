#include "dynarray.h"
#include "minitest.h"

static void test_push_and_get(void) {
    DynArray a;
    CHECK(dynarray_init(&a));
    for (int i = 0; i < 100; i++) {
        CHECK(dynarray_push(&a, i * 2));
    }
    CHECK(a.size == 100);
    CHECK(a.capacity >= 100);
    int v = -1;
    CHECK(dynarray_get(&a, 0, &v) && v == 0);
    CHECK(dynarray_get(&a, 99, &v) && v == 198);
    CHECK(!dynarray_get(&a, 100, &v)); /* out of range */
    dynarray_free(&a);
}

static void test_pop(void) {
    DynArray a;
    CHECK(dynarray_init(&a));
    int v = 0;
    CHECK(!dynarray_pop(&a, &v)); /* empty */
    dynarray_push(&a, 7);
    dynarray_push(&a, 8);
    CHECK(dynarray_pop(&a, &v) && v == 8);
    CHECK(dynarray_pop(&a, &v) && v == 7);
    CHECK(a.size == 0);
    dynarray_free(&a);
}

static void test_set(void) {
    DynArray a;
    CHECK(dynarray_init(&a));
    dynarray_push(&a, 1);
    CHECK(dynarray_set(&a, 0, 42));
    CHECK(!dynarray_set(&a, 1, 5));
    int v = 0;
    CHECK(dynarray_get(&a, 0, &v) && v == 42);
    dynarray_free(&a);
}

static void test_insert_remove(void) {
    DynArray a;
    CHECK(dynarray_init(&a));
    dynarray_push(&a, 1);
    dynarray_push(&a, 3);
    CHECK(dynarray_insert(&a, 1, 2));  /* 1 2 3 */
    CHECK(dynarray_insert(&a, 0, 0));  /* 0 1 2 3 */
    CHECK(dynarray_insert(&a, 4, 4));  /* append: 0 1 2 3 4 */
    CHECK(!dynarray_insert(&a, 9, 9)); /* bad index */
    CHECK(a.size == 5);
    for (int i = 0; i < 5; i++) {
        int v = -1;
        CHECK(dynarray_get(&a, (size_t)i, &v) && v == i);
    }
    CHECK(dynarray_remove(&a, 0));     /* 1 2 3 4 */
    CHECK(dynarray_remove(&a, 3));     /* 1 2 3 */
    CHECK(!dynarray_remove(&a, 3));
    int v = 0;
    CHECK(a.size == 3);
    CHECK(dynarray_get(&a, 0, &v) && v == 1);
    CHECK(dynarray_get(&a, 2, &v) && v == 3);
    dynarray_free(&a);
}

static void test_free_twice_is_safe(void) {
    DynArray a;
    CHECK(dynarray_init(&a));
    dynarray_free(&a);
    dynarray_free(&a);
    CHECK(a.data == NULL);
}

int main(void) {
    RUN(test_push_and_get);
    RUN(test_pop);
    RUN(test_set);
    RUN(test_insert_remove);
    RUN(test_free_twice_is_safe);
    return TEST_SUMMARY();
}
