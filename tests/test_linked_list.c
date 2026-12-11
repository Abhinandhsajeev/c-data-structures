#include "linked_list.h"
#include "minitest.h"

static void test_push_front_and_pop(void) {
    LinkedList l;
    list_init(&l);
    int v = 0;
    CHECK(!list_pop_front(&l, &v)); /* empty */
    CHECK(list_push_front(&l, 1));
    CHECK(list_push_front(&l, 2));
    CHECK(l.size == 2);
    CHECK(list_pop_front(&l, &v) && v == 2);
    CHECK(list_pop_front(&l, &v) && v == 1);
    CHECK(l.size == 0 && l.head == NULL);
    list_free(&l);
}

static void test_push_back_order(void) {
    LinkedList l;
    list_init(&l);
    for (int i = 0; i < 5; i++) {
        CHECK(list_push_back(&l, i));
    }
    int expected = 0;
    for (const Node *n = l.head; n != NULL; n = n->next) {
        CHECK(n->value == expected++);
    }
    CHECK(expected == 5);
    list_free(&l);
}

static void test_contains_and_remove(void) {
    LinkedList l;
    list_init(&l);
    for (int i = 1; i <= 4; i++) {
        list_push_back(&l, i);
    }
    CHECK(list_contains(&l, 3));
    CHECK(!list_contains(&l, 99));
    CHECK(list_remove(&l, 1));   /* head */
    CHECK(list_remove(&l, 4));   /* tail */
    CHECK(list_remove(&l, 3));   /* middle */
    CHECK(!list_remove(&l, 99)); /* absent */
    CHECK(l.size == 1);
    CHECK(l.head != NULL && l.head->value == 2);
    list_free(&l);
}

static void test_reverse(void) {
    LinkedList l;
    list_init(&l);
    for (int i = 1; i <= 4; i++) {
        list_push_back(&l, i);
    }
    list_reverse(&l);
    int expected = 4;
    for (const Node *n = l.head; n != NULL; n = n->next) {
        CHECK(n->value == expected--);
    }
    CHECK(expected == 0);
    list_free(&l);

    LinkedList empty;
    list_init(&empty);
    list_reverse(&empty); /* must not crash */
    CHECK(empty.head == NULL);
}

int main(void) {
    RUN(test_push_front_and_pop);
    RUN(test_push_back_order);
    RUN(test_contains_and_remove);
    RUN(test_reverse);
    return TEST_SUMMARY();
}
