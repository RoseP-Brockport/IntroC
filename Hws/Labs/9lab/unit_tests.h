#ifndef UNIT_TESTS_H
#define UNIT_TESTS_H

#define TRUE (1)
#define FALSE (0)

extern int assert_int_equal(const char *name, int expected, int actual,
                            int test_number);
extern int assert_uint_equal(const char *name, unsigned int expected,
                             unsigned int actual, int test_number);

extern int test(void);

#endif
