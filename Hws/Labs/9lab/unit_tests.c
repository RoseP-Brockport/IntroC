#include <limits.h>
#include <stdio.h>

#include "unit_tests.h"
#include "bits.h"

int assert_int_equal(const char *name, int expected, int actual, int test_number) {
    if (expected == actual) {
        printf("[PASS] Test %d: %s\n", test_number, name);
        return TRUE;
    }
    printf("[FAIL] Test %d: %s\n", test_number, name);
    printf("\tExpected: %d\n", expected);
    printf("\tActual:   %d\n", actual);
    return FALSE;
}

int assert_uint_equal(const char *name, unsigned int expected,
                      unsigned int actual, int test_number) {
    if (expected == actual) {
        printf("[PASS] Test %d: %s\n", test_number, name);
        return TRUE;
    }
    printf("[FAIL] Test %d: %s\n", test_number, name);
    printf("\tExpected: %u\n", expected);
    printf("\tActual:   %u\n", actual);
    return FALSE;
}

int test(void) {
    int fc = 0;
    int tr = 0;
    const unsigned int top_position =
        (unsigned int)(sizeof(unsigned int) * CHAR_BIT - 1U);
    const unsigned int top_bit = 1U << top_position;

    printf("\n===== is_set =====\n");
    tr++;
    if (!assert_int_equal("zero: bit 0 unset", 0, is_set(0U, 0U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("zero: bit 7 unset", 0, is_set(0U, 7U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("13: bit 0 set", 1, is_set(13U, 0U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("13: bit 1 unset", 0, is_set(13U, 1U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("13: bit 2 set", 1, is_set(13U, 2U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("13: bit 3 set", 1, is_set(13U, 3U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("13: bit 4 unset", 0, is_set(13U, 4U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("highest bit set", 1,
                          is_set(top_bit, top_position), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("highest bit unset", 0,
                          is_set(UINT_MAX ^ top_bit, top_position), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("all ones: bit 5 set", 1,
                          is_set(UINT_MAX, 5U), tr)) {
        fc++;
    }

    printf("\n===== count_set =====\n");
    tr++;
    if (!assert_int_equal("zero has no set bits", 0, count_set(0U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("one set bit", 1, count_set(1U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("13 (1101) has three set bits", 3,
                          count_set(13U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("15 (1111) has four set bits", 4,
                          count_set(15U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("240 (11110000) has four set bits", 4,
                          count_set(240U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("170 (10101010) has four set bits", 4,
                          count_set(170U), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("only highest bit set", 1,
                          count_set(top_bit), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("all bits set", (int)(sizeof(unsigned int) * CHAR_BIT),
                          count_set(UINT_MAX), tr)) {
        fc++;
    }
    tr++;
    if (!assert_int_equal("all except lowest bit set",
                          (int)(sizeof(unsigned int) * CHAR_BIT) - 1,
                          count_set(UINT_MAX - 1U), tr)) {
        fc++;
    }

    printf("\n===== mul_div =====\n");
    {
        unsigned int bits = 12U;
        mul_div(&bits, 1);
        tr++;
        if (!assert_uint_equal("multiply 12 by 2", 24U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 12U;
        mul_div(&bits, 2);
        tr++;
        if (!assert_uint_equal("multiply 12 by 4", 48U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 12U;
        mul_div(&bits, 3);
        tr++;
        if (!assert_uint_equal("multiply 12 by 8", 96U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 48U;
        mul_div(&bits, -1);
        tr++;
        if (!assert_uint_equal("divide 48 by 2", 24U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 48U;
        mul_div(&bits, -2);
        tr++;
        if (!assert_uint_equal("divide 48 by 4", 12U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 13U;
        mul_div(&bits, -1);
        tr++;
        if (!assert_uint_equal("divide 13 by 2: truncate", 6U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 13U;
        mul_div(&bits, -2);
        tr++;
        if (!assert_uint_equal("divide 13 by 4: truncate", 3U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 13U;
        mul_div(&bits, 0);
        tr++;
        if (!assert_uint_equal("zero exponent: unchanged", 13U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 0U;
        mul_div(&bits, 3);
        tr++;
        if (!assert_uint_equal("multiply zero", 0U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 1U;
        mul_div(&bits, -1);
        tr++;
        if (!assert_uint_equal("divide 1 by 2: truncate to zero", 0U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 7U;
        mul_div(&bits, 4);
        tr++;
        if (!assert_uint_equal("multiply 7 by 16", 112U, bits, tr)) {
            fc++;
        }
    }

    printf("\n===== flip_bit =====\n");
    {
        unsigned int bits = 13U;
        flip_bit(&bits, 0U);
        tr++;
        if (!assert_uint_equal("13: clear bit 0", 12U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 13U;
        flip_bit(&bits, 1U);
        tr++;
        if (!assert_uint_equal("13: set bit 1", 15U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 13U;
        flip_bit(&bits, 2U);
        tr++;
        if (!assert_uint_equal("13: clear bit 2", 9U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 13U;
        flip_bit(&bits, 3U);
        tr++;
        if (!assert_uint_equal("13: clear bit 3", 5U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 13U;
        flip_bit(&bits, 4U);
        tr++;
        if (!assert_uint_equal("13: set bit 4", 29U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 0U;
        flip_bit(&bits, 3U);
        tr++;
        if (!assert_uint_equal("zero: set bit 3", 8U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 1U;
        flip_bit(&bits, 0U);
        tr++;
        if (!assert_uint_equal("one: clear only set bit", 0U, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = UINT_MAX;
        flip_bit(&bits, 0U);
        tr++;
        if (!assert_uint_equal("all ones: clear lowest bit", UINT_MAX - 1U,
                               bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = 0U;
        flip_bit(&bits, top_position);
        tr++;
        if (!assert_uint_equal("set highest bit", top_bit, bits, tr)) {
            fc++;
        }
    }
    {
        unsigned int bits = top_bit;
        flip_bit(&bits, top_position);
        tr++;
        if (!assert_uint_equal("clear highest bit", 0U, bits, tr)) {
            fc++;
        }
    }

    printf("\n===== TEST SUMMARY =====\n");
    printf("Total:  %d\n", tr);
    printf("Passed: %d\n", tr - fc);
    printf("Failed: %d\n", fc);
    return fc;
}

int main() {

    return test();

}