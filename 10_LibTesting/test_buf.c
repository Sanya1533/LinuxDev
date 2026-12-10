#include <check.h>
#include <stdlib.h>

#include "buf.h"

START_TEST(test_initialization_and_clear)
{
    float *values = NULL;

    ck_assert_uint_eq(buf_capacity(values), 0);
    ck_assert_uint_eq(buf_size(values), 0);

    buf_push(values, 1.3f);
    ck_assert_uint_eq(buf_size(values), 1);
    ck_assert(values[0] == 1.3f);

    buf_clear(values);
    ck_assert_uint_eq(buf_size(values), 0);
    ck_assert_ptr_nonnull(values);

    buf_free(values);
    ck_assert_ptr_null(values);

    buf_clear(values);
    ck_assert_uint_eq(buf_size(values), 0);
}
END_TEST

START_TEST(test_push_and_values)
{
    long *values = NULL;
    int index;

    for (index = 0; index < 10000; index++) {
        buf_push(values, index);
    }

    ck_assert_uint_eq(buf_size(values), 10000);
    for (index = 0; index < 10000; index++) {
        ck_assert_int_eq(values[index], index);
    }

    buf_free(values);
}
END_TEST

START_TEST(test_grow_and_truncate)
{
    long *values = NULL;

    buf_grow(values, 1000);
    ck_assert_uint_eq(buf_capacity(values), 1000);
    ck_assert_uint_eq(buf_size(values), 0);

    buf_trunc(values, 100);
    ck_assert_uint_eq(buf_capacity(values), 100);

    buf_free(values);
}
END_TEST

START_TEST(test_push_and_pop)
{
    float *values = NULL;

    buf_push(values, 1.1f);
    buf_push(values, 1.2f);
    buf_push(values, 1.3f);
    buf_push(values, 1.4f);

    ck_assert_uint_eq(buf_size(values), 4);
    ck_assert(buf_pop(values) == 1.4f);
    buf_trunc(values, 3);
    ck_assert_uint_eq(buf_size(values), 3);
    ck_assert(buf_pop(values) == 1.3f);
    ck_assert(buf_pop(values) == 1.2f);
    ck_assert(buf_pop(values) == 1.1f);
    ck_assert_uint_eq(buf_size(values), 0);

    buf_free(values);
}
END_TEST

int main(void)
{
    Suite *suite = suite_create("growable buffer");
    TCase *basic = tcase_create("basic operations");
    TCase *resize = tcase_create("resizing");
    SRunner *runner;
    int failures;

    tcase_add_test(basic, test_initialization_and_clear);
    tcase_add_test(basic, test_push_and_values);
    tcase_add_test(basic, test_push_and_pop);
    tcase_add_test(resize, test_grow_and_truncate);
    suite_add_tcase(suite, basic);
    suite_add_tcase(suite, resize);

    runner = srunner_create(suite);
    srunner_run_all(runner, CK_NORMAL);
    failures = srunner_ntests_failed(runner);
    srunner_free(runner);

    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
