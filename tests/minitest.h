#ifndef MINITEST_H
#define MINITEST_H

/* A tiny dependency-free test helper. Each test file has its own main(). */

#include <stdio.h>

static int mt_failures = 0;
static int mt_checks = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        mt_checks++;                                                       \
        if (!(cond)) {                                                     \
            mt_failures++;                                                 \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        }                                                                  \
    } while (0)

#define RUN(test_fn)                \
    do {                            \
        printf("running %s\n", #test_fn); \
        test_fn();                  \
    } while (0)

#define TEST_SUMMARY()                                              \
    (printf("%d checks, %d failed\n", mt_checks, mt_failures),      \
     mt_failures == 0 ? 0 : 1)

#endif /* MINITEST_H */
