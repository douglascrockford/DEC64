/* dec64_test.c

This is a test of dec64.obj.

dec64.com
2025-12-14
Public Domain

No warranty.
*/

#include <stdio.h>
#include "dec64.h"

#define false DEC64_FALSE
#define true  DEC64_TRUE

static int level;
static int nr_fail;
static int nr_pass;

/* constants */

static dec64 almost_negative_one;
static dec64 almost_one;
static dec64 cent;
static dec64 e;
static dec64 eight;
static dec64 epsilon;
static dec64 five;
static dec64 four;
static dec64 googol;
static dec64 half;
static dec64 maxint;
static dec64 maxint_plus;
static dec64 maxnum;
static dec64 minnum;
static dec64 nan;
static dec64 nonnan;
static dec64 negative_epsilon;
static dec64 negative_four;
static dec64 negative_maxint;
static dec64 negative_maxint_minus;
static dec64 negative_maxnum;
static dec64 negative_minnum;
static dec64 negative_nine;
static dec64 negative_one;
static dec64 negative_two;
static dec64 negative_pi;
static dec64 negative_three;
static dec64 nine;
static dec64 one;
static dec64 one_over_maxint;
static dec64 pi;
static dec64 seven;
static dec64 six;
static dec64 ten;
static dec64 three;
static dec64 two;
static dec64 two_55;
static dec64 zero;
static dec64 zip;
static void define_constants() {
    nan = DEC64_NULL;                                       /* not a number */
    nonnan = 128;                                           /* a non-normal nan */
    zero = DEC64_ZERO;                                      /* 0 */
    zip = 250;                                              /* a non normal 0 */
    one = DEC64_ONE;                                        /* 1 */
    two = DEC64_TWO;                                        /* 2 */
    three = dec64_new(3, 0);                                /* 3 */
    four = dec64_new(4, 0);                                 /* 4 */
    five = dec64_new(5, 0);                                 /* 5 */
    six = dec64_new(6, 0);                                  /* 6 */
    seven = dec64_new(7, 0);                                /* 7 */
    eight = dec64_new(8, 0);                                /* 8 */
    nine = dec64_new(9, 0);                                 /* 9 */
    ten = dec64_new(10, 0);                                 /* 10 */
    minnum = dec64_new(1, -127);                            /* the smallest possible number */
    epsilon = dec64_new(1, -16);                            /* the smallest number addable to 1 */
    negative_epsilon = dec64_new(-1, -16);

    cent = dec64_new(1, -2);                                /* 0.01 */
    half = dec64_new(5, -1);                                /* 0.5 */
    almost_one = dec64_new(9999999999999999, -16);          /* 0.9999999999999999 */
    e = dec64_new(27182818284590452, -16);                  /* e */
    pi = dec64_new(31415926535897932, -16);                 /* pi */

    maxint = dec64_new(36028797018963967, 0);               /* the largest normal integer */
    maxint_plus = dec64_new(3602879701896397, 1);           /* the smallest number larger than maxint */
    one_over_maxint = dec64_new(27755575615628914, -33);    /* one / maxint */
    maxnum = dec64_new(36028797018963967, 127);             /* the largest possible number */
    googol = dec64_new(1, 100);                             /* googol */
    two_55 = dec64_new(36028797018963968, 0);               /* 2 ** 55 */

    negative_minnum = dec64_new(-1, -127);                  /* the smallest possible negative number */
    negative_one = dec64_new(-1, 0);                        /* -1 */
    negative_two = dec64_new(-2, 0);                        /* -2 */
    negative_three = dec64_new(-3, 0);                      /* -3 */
    negative_four = dec64_new(-4, 0);                       /* -4 */
    negative_nine = dec64_new(-9, 0);                       /* -9 */
    negative_pi = dec64_new(-31415926535897932, -16);       /* -pi */
    negative_maxint = dec64_new(-36028797018963968, 0);     /* the largest negative normal integer */
    negative_maxint_minus = dec64_new(-3602879701896397, 1);/* negative_maxint - 1 */
    negative_maxnum = dec64_new(-36028797018963968, 127);   /* the largest possible negative number */
    almost_negative_one = dec64_new(-9999999999999999, -16);/* -0.9999999999999999 */
}

static void print_dec64(dec64 number) {
    int64 exponent = dec64_exponent(number);
    int64 coefficient = dec64_coefficient(number);
    if (number == nan) {
        printf("                   nan");
    } else if (number == DEC64_TRUE) {
        printf("                   true");
    } else if (number == DEC64_FALSE) {
        printf("                   false");
    } else {
        printf("%20lli", coefficient);
        if (exponent == -128) {
            printf(" nan");
        } else if (exponent != 0) {
            printf("e%-+4lli", exponent);
        }
    }
}

static dec64 normal(dec64 number) {
    int64 coef;
    int64 coefficient = dec64_coefficient(number);
    int64 exponent = dec64_exponent(number);
    if (exponent == 0) {
        return number;
    }
    if (exponent < 0) {
        do {
            coef = coefficient / 10;
            if (coefficient != coef * 10) {
                break;
            }
            coefficient = coef;
            exponent += 1;
        } while (exponent < 0);
    } else {
        do {
            coef = coefficient * 10;
            if (coef >= 36028797018963968 || coef < -36028797018963968) {
                break;
            }
            coefficient = coef;
            exponent -= 1;
        } while (exponent > 0);
    }
    return dec64_new(coefficient, exponent);
}

static int compare(dec64 first, dec64 second) {
    if (
        first != 0
        && second != 0
        && (first & 255) != 128
        && (second & 255) != 128
    ) {
        first = normal(first);
        second = normal(second);
    }
    return first == second;
}

static void judge_is_false(
    dec64 expected,
    dec64 actual,
    char* name,
    char* comment
) {
    if (compare(expected, actual)) {
        nr_pass += 1;
        if (level >= 3) {
            printf("\n\npass %s: %s", name, comment);
            printf("\n%-4s", "=");
            print_dec64(actual);
        }
    } else {
        nr_fail += 1;
        if (level >= 1) {
            printf("\n\nFAIL %s: %s", name, comment);
            if (level >= 2) {
                printf("\n%-4s", "?");
                print_dec64(actual);
                printf("\n%-4s", "=");
                print_dec64(expected);
            }
        }
    }
}

static void judge_unary(
    dec64 first,
    dec64 expected,
    dec64 actual,
    char* name,
    char* op,
    char* comment
) {
    if (compare(expected, actual)) {
        nr_pass += 1;
        if (level >= 3) {
            printf("\n\npass %s: %s", name, comment);
            printf("\n%-4s", op);
            print_dec64(first);
            printf("\n%-4s", "=");
            print_dec64(actual);
        }
    } else {
        nr_fail += 1;
        if (level >= 1) {
            printf("\n\nFAIL %s: %s", name, comment);
            if (level >= 2) {
                printf("\n%-4s", op);
                print_dec64(first);
                printf("\n%-4s", "?");
                print_dec64(actual);
                printf("\n%-4s", "=");
                print_dec64(expected);
            }
        }
    }
}

static void judge_unary_exact(
    dec64 first,
    dec64 expected,
    dec64 actual,
    char* name,
    char* op,
    char* comment
) {
    if (expected == actual) {
        nr_pass += 1;
        if (level >= 3) {
            printf("\n\npass %s: %s", name, comment);
            printf("\n%-4s", op);
            print_dec64(first);
            printf("\n%-4s", "=");
            print_dec64(actual);
        }
    } else {
        nr_fail += 1;
        if (level >= 1) {
            printf("\n\nFAIL %s: %s", name, comment);
            if (level >= 2) {
                printf("\n%-4s", op);
                print_dec64(first);
                printf("\n%-4s", "?");
                print_dec64(actual);
                printf("\n%-4s", "=");
                print_dec64(expected);
            }
        }
    }
}

static void judge_binary(
    dec64 first,
    dec64 second,
    dec64 expected,
    dec64 actual,
    char* name,
    char* op,
    char* comment
) {
    if (compare(expected, actual)) {
        nr_pass += 1;
        if (level >= 3) {
            printf("\n\npass %s: %s", name, comment);
            printf("\n%-4s", "");
            print_dec64(first);
            printf("\n%-4s", op);
            print_dec64(second);
            printf("\n%-4s", "=");
            print_dec64(actual);
        }
    } else {
        nr_fail += 1;
        if (level >= 1) {
            printf("\n\nFAIL %s: %s", name, comment);
            if (level >= 2) {
                printf("\n%-4s", "");
                print_dec64(first);
                printf("\n%-4s", op);
                print_dec64(second);
                printf("\n%-4s", "?");
                print_dec64(actual);
                printf("\n%-4s", "=");
                print_dec64(expected);
            }
        }
    }
}

static void judge_communitive(
    dec64 first,
    dec64 second,
    dec64 expected,
    dec64 actual,
    char* name,
    char* op,
    char* comment
) {
    judge_binary(first, second, expected, actual, name, op, comment);
    if (first != second) {
        judge_binary(second, first, expected, actual, name, op, comment);
    }
}

static void judge_ternary(
    dec64 first,
    dec64 second,
    dec64 third,
    dec64 expected,
    dec64 actual,
    char* name,
    char* op,
    char* other_op,
    char* comment
) {
    if (compare(expected, actual)) {
        nr_pass += 1;
        if (level >= 3) {
            printf("\n\npass %s: %s", name, comment);
            printf("\n%-4s", "");
            print_dec64(first);
            printf("\n%-4s", op);
            print_dec64(second);
            printf("\n%-4s", other_op);
            print_dec64(third);
            printf("\n%-4s", "=");
            print_dec64(actual);
        }
    } else {
        nr_fail += 1;
        if (level >= 1) {
            printf("\n\nFAIL %s: %s", name, comment);
            if (level >= 2) {
                printf("\n%-4s", "");
                print_dec64(first);
                printf("\n%-4s", op);
                print_dec64(second);
                printf("\n%-4s", other_op);
                print_dec64(third);
                printf("\n%-4s", "?");
                print_dec64(actual);
                printf("\n%-4s", "=");
                print_dec64(expected);
            }
        }
    }
}

static void test_abs(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_abs(first);
    judge_unary(first, expected, actual, "abs", "a", comment);
}

static void test_add(dec64 first, dec64 second, dec64 expected, char* comment) {
    dec64 actual = dec64_add(first, second);
    judge_communitive(first, second, expected, actual, "add", "+", comment);
}

static void test_ceiling(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_ceiling(first);
    judge_unary(first, expected, actual, "ceiling", "c", comment);
}

static void test_dec(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_dec(first);
    judge_unary(first, expected, actual, "dec", "d", comment);
}
static void test_divide(
    dec64 first,
    dec64 second,
    dec64 expected,
    char* comment
) {
    dec64 actual = dec64_divide(first, second);
    judge_binary(first, second, expected, actual, "divide", "/", comment);
}

static void test_floor(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_floor(first);
    judge_unary(first, expected, actual, "floor", "f", comment);
}

static void test_inc(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_inc(first);
    judge_unary(first, expected, actual, "inc", "i", comment);
}

static void test_integer_divide(
    dec64 first,
    dec64 second,
    dec64 expected,
    char* comment
) {
    dec64 actual = dec64_integer_divide(first, second);
    judge_binary(
        first,
        second,
        expected,
        actual,
        "integer_divide",
        "/",
        comment
    );
}

static void test_is_equal(
    dec64 first,
    dec64 second,
    dec64 expected,
    char* comment
) {
    dec64 actual = dec64_is_equal(first, second);
    judge_communitive(first, second, expected, actual, "equal", "=", comment);
}

static void test_is_integer(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_is_integer(first);
    judge_unary(first, expected, actual, "is_integer", "i", comment);
}

static void test_is_less(
    dec64 first,
    dec64 second,
    dec64 expected,
    char* comment
) {
    dec64 actual = dec64_is_less(first, second);
    judge_binary(first, second, expected, actual, "less", "<", comment);
}

static void test_is_nan(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_is_nan(first);
    judge_unary(first, expected, actual, "is_nan", "n", comment);
}

static void test_is_zero(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_is_zero(first);
    judge_unary(first, expected, actual, "is_zero", "0", comment);
}

static void test_modulo(
    dec64 first,
    dec64 second,
    dec64 expected,
    char* comment
) {
    dec64 actual = dec64_modulo(first, second);
    judge_binary(first, second, expected, actual, "modulo", "%", comment);
}

static void test_multiply(
    dec64 first,
    dec64 second,
    dec64 expected,
    char* comment
) {
    dec64 actual = dec64_multiply(first, second);
    judge_communitive(
        first,
        second,
        expected,
        actual,
        "multiply",
        "*",
        comment
    );
}

static void test_multiply_add(
    dec64 first,
    dec64 second,
    dec64 third,
    dec64 expected,
    char* comment
) {
    dec64 actual = dec64_multiply_add(first, second, third);
    judge_ternary(
        first,
        second,
        third,
        expected,
        actual,
        "multiply_add",
        "*",
        "+",
        comment
    );
}

static void test_multiply_divide(
    dec64 first,
    dec64 second,
    dec64 third,
    dec64 expected,
    char* comment
) {
    dec64 actual = dec64_multiply_divide(first, second, third);
    judge_ternary(
        first,
        second,
        third,
        expected,
        actual,
        "multiply_divide",
        "*",
        "/",
        comment
    );
}

static void test_neg(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_neg(first);
    judge_unary(first, expected, actual, "neg", "n", comment);
}

static void test_new(
    int64 coefficient,
    int64 exponent,
    dec64 expected,
    char* comment
) {
    dec64 actual = dec64_new(coefficient, exponent);
    judge_is_false(expected, actual, "new", comment);
}

static void test_normal(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_normal(first);
    judge_unary_exact(first, expected, actual, "normal", "n", comment);
}

static void test_is_false(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_is_false(first);
    judge_unary(first, expected, actual, "is_false", "!", comment);
}

static void test_round(
    dec64 first,
    dec64 second,
    dec64 expected,
    char* comment
) {
    dec64 actual = dec64_round(first, second);
    judge_binary(first, second, expected, actual, "round", "r", comment);
}

static void test_signum(dec64 first, dec64 expected, char* comment) {
    dec64 actual = dec64_signum(first);
    judge_unary(first, expected, actual, "signum", "s", comment);
}

static void test_subtract(
    dec64 first,
    dec64 second,
    dec64 expected,
    char* comment
) {
    dec64 actual = dec64_subtract(first, second);
    judge_binary(first, second, expected, actual, "subtract", "-", comment);
}

static void test_all_abs() {
    test_abs(nan, nan, "nan");
    test_abs(nonnan, nan, "nonnan");
    test_abs(zero, zero, "zero");
    test_abs(zip, zero, "zip");
    test_abs(100, zero, "zero alias");
    test_abs(one, one, "one");
    test_abs(negative_one, one, "-1");
    test_abs(almost_negative_one, almost_one, "almost_negative_one");
    test_abs(negative_maxint, maxint_plus, "-maxint");
    test_abs(negative_maxnum, nan, "-maxnum");
    test_abs(maxnum, maxnum, "maxnum");
}

static void test_all_add() {
    test_add(nan, zero, nan, "nan + zero");
    test_add(nan, nan, nan, "nan + nan");
    test_add(nonnan, one, nan, "nonnan + 1");
    test_add(nonnan, nonnan, nan, "nonnan + nonnan");
    test_add(zero, nonnan, nan, "0 + nonnan");
    test_add(zero, zip, zero, "zero + zip");
    test_add(zip, zero, zero, "zip + zero");
    test_add(zip, zip, zero, "zip + zip");
    test_add(almost_one, epsilon, one, "almost_one + epsilon");
    test_add(almost_one, nine, ten, "almost_one + 1");
    test_add(one, nan, nan, "one + nan");
    test_add(one, one, two, "one + one");
    test_add(one, cent, dec64_new(101, -2), "one + cent");
    test_add(one, epsilon, dec64_new(10000000000000001, -16), "1 + epsilon");
    test_add(three, four, seven, "three + four");
    test_add(four, epsilon, dec64_new(4000000000000000, -15), "4 + epsilon");
    test_add(dec64_new(1, 2), dec64_new(-1, -2), dec64_new(9999, -2), "100 - 0.01");
    test_add(dec64_new(10, 10), dec64_new(20, 10), dec64_new(30, 10), "10e10 + 20e10");
    test_add(dec64_new(199, -2), dec64_new(299, -2), dec64_new(498, -2), "1.99 + 2.99");
    test_add(dec64_new(36028797018963967, 126), dec64_new(36028797018963967, 126), dec64_new(7205759403792793, 127), "test overflow with big exponents");
    test_add(dec64_new(9999999999999999, 0), one, dec64_new(10000000000000000, 0), "9999999999999999 + 1");
    test_add(negative_one, epsilon, almost_negative_one, "-1 + epsilon");
    test_add(negative_pi, pi, zero, "-pi + pi");
    test_add(maxint, one, maxint_plus, "maxint + one");
    test_add(maxint, half, maxint_plus, "maxint + half");
    test_add(maxint, cent, maxint, "maxint + cent");
    test_add(maxint, dec64_new(4999999999, -11), maxint, "maxint + 0.4999999999");
    test_add(maxint, maxint, dec64_new(7205759403792793, 1), "maxint + maxint");
    test_add(maxint, dec64_new(111, -2), maxint_plus, "maxint + 1.11");
    test_add(maxint, dec64_new(36028797018963967, -20), maxint, "maxint + something too small");
    test_add(maxint, dec64_new(30000000000000000, -16), maxint_plus, "maxint + 3");
    test_add(maxint, dec64_new(20000000000000000, -16), maxint_plus, "maxint + something too small");
    test_add(maxint, negative_maxint, dec64_new(-1, 0), "maxint + -maxint");
    test_add(maxnum, dec64_new(1, -127), maxnum, "insignificance");
    test_add(maxnum, one, maxnum, "insignificance");
    test_add(maxnum, maxint, maxnum, "insignificance");
    test_add(maxnum, dec64_new(1, 127), nan, "overflow the exponent");
    test_add(maxnum, dec64_new(10, 126), nan, "overflow the exponent");
    test_add(maxnum, dec64_new(100, 125), nan, "overflow the exponent");
    test_add(maxnum, dec64_new(1000, 124), nan, "overflow the exponent");
    test_add(maxnum, dec64_new(500, 124), nan, "overflow the exponent");
    test_add(maxnum, maxnum, nan, "overflow the exponent");
    test_add(maxnum, dec64_new(-36028797018963967, 127), zero, "extreme zero");
    test_add(almost_negative_one, one, epsilon, "almost_negative_one + one");
    test_add(almost_negative_one, almost_one, zero, "almost_negative_one + almost_one");
    test_add(dec64_new(1, -1), dec64_new(1, -3), dec64_new(101, -3), "0.1 + 0.001");
    test_add(dec64_new(1, -1), dec64_new(1, -17), dec64_new(10000000000000001, -17), "0.1 + 1e-16");
    test_add(dec64_new(7182818284590704, -16), one, dec64_new(17182818284590704, -16), "7182818284590704e-16 + 1");
    test_add(dec64_new(7182818284590704, -16), dec64_new(10, -1), dec64_new(17182818284590704, -16), "7182818284590704e-16 + 10e-1");
    test_add(dec64_new(4000000000000000, -16), dec64_new(10, -1), dec64_new(14000000000000000, -16), "4000000000000000e-16 + 10e-1");
    test_add(dec64_new(1, -1), dec64_new(2, -1), dec64_new(3, -1), "0.1 + 0.2");
    test_add(dec64_new(30000000000000000, 1), dec64_new(-51, -1), dec64_new(29999999999999999, 1), "30000000000000000e1 + -51e-1");
    test_add(dec64_new(31596999594149317, 0), dec64_new(-157, -2), dec64_new(31596999594149315, 0), "31596999594149317 + -157e-2");
    test_add(dec64_new(92, 17), dec64_new(36000000000000000, 0), dec64_new(9236, 15), "92e17 + 36000000000000000");
    test_add(dec64_new(-92, 17), dec64_new(-36000000000000000, 0), dec64_new(-9236, 15), "-92e17 + -36000000000000000");
    test_add(dec64_new(9223372036854775, 3), dec64_new(8080, -1), dec64_new(9223372036854776, 3), "9223372036854775e3 + 808");
    test_add(dec64_new(-36028797018963968, 1), dec64_new(-35, -1), dec64_new(-36028797018963968, 1), "-36028797018963968e1 + -35e-1");
    test_add(dec64_new(-36028797018963967, 13), dec64_new(-1357, 10), dec64_new(-36028797018963968, 13), "-36028797018963967e13 + -1357e10");
    test_add(dec64_new(36028797018963967, 0), dec64_new(-501, -3), dec64_new(36028797018963966, 0), "36028797018963967 + -501e-3");
    test_add(dec64_new(-36028797018963967, 0), dec64_new(501, -3), dec64_new(-36028797018963966, 0), "-36028797018963967 + 501e-3");
    test_add(dec64_new(32903026677626369, 0), dec64_new(-454950627, -5), dec64_new(32903026677621819, 0), "32903026677626369 + -454950627e-5");
    test_add(dec64_new(6000000000000000, 0), dec64_new(-5051, -4), dec64_new(5999999999999999, 0), "6000000000000000 + -5051e-4");
}

static void test_all_ceiling() {
    test_ceiling(nan, nan, "nan");
    test_ceiling(nonnan, nan, "nonnan");
    test_ceiling(zero, zero, "zero");
    test_ceiling(zip, zero, "zip");
    test_ceiling(minnum, one, "minnum");
    test_ceiling(epsilon, one, "epsilon");
    test_ceiling(negative_epsilon, zero, "negative_epsilon");
    test_ceiling(cent, one, "cent");
    test_ceiling(half, one, "half");
    test_ceiling(one, one, "one");
    test_ceiling(negative_one, negative_one, "negative_one");
    test_ceiling(dec64_new(10000000000000001, -16), two, "1.0000000000000001");
    test_ceiling(dec64_new(-10000000000000001, -16), negative_one, "-1.0000000000000001");
    test_ceiling(dec64_new(20000000000000000, -16), two, "two");
    test_ceiling(e, three, "e");
    test_ceiling(pi, four, "pi");
    test_ceiling(negative_pi, dec64_new(-3, 0), "-pi");
    test_ceiling(maxint, maxint, "maxint");
    test_ceiling(maxnum, maxnum, "maxnum");
    test_ceiling(negative_maxint, negative_maxint, "negative_maxint");
    test_ceiling(dec64_new(11111111111111111, -17), one, "0.1...");
    test_ceiling(dec64_new(22222222222222222, -17), one, "0.2...");
    test_ceiling(dec64_new(33333333333333333, -17), one, "0.3...");
    test_ceiling(dec64_new(4444444444444444, -16), one, "0.4...");
    test_ceiling(dec64_new(5555555555555556, -16), one, "0.5...");
    test_ceiling(dec64_new(6666666666666667, -16), one, "0.6...");
    test_ceiling(dec64_new(7777777777777778, -16), one, "0.7...");
    test_ceiling(dec64_new(8888888888888889, -16), one, "0.8...");
    test_ceiling(dec64_new(10000000000000000, -16), one, "1");
    test_ceiling(dec64_new(-12500000000000000, -16), dec64_new(-1, 0), "-1.25");
    test_ceiling(dec64_new(-1500000000000000, -15), dec64_new(-1, 0), "-1.5");
    test_ceiling(dec64_new(-1560000000000000, -15), dec64_new(-1, 0), "-1.56");
    test_ceiling(dec64_new(-11111111111111111, -17), zero, "-0.1...");
    test_ceiling(dec64_new(-22222222222222222, -17), zero, "-0.2...");
    test_ceiling(dec64_new(-33333333333333333, -17), zero, "-0.3...");
    test_ceiling(dec64_new(-4444444444444444, -16), zero, "-0.4...");
    test_ceiling(dec64_new(-5555555555555556, -16), zero, "-0.5...");
    test_ceiling(dec64_new(-6666666666666667, -16), zero, "-0.6...");
    test_ceiling(dec64_new(-7777777777777778, -16), zero, "-0.7...");
    test_ceiling(dec64_new(-8888888888888889, -16), zero, "-0.8...");
    test_ceiling(dec64_new(-10000000000000000, -16), negative_one, "-10000000000000000e-16");
    test_ceiling(dec64_new(449, -2), five, "4.49");
    test_ceiling(dec64_new(-449, -2), dec64_new(-4, 0), "-4.49");
    test_ceiling(dec64_new(450, -2), five, "4.50");
    test_ceiling(dec64_new(-450, -2), dec64_new(-4, 0), "-4.50");
    test_ceiling(dec64_new(9, -1), one, "0.9");
    test_ceiling(dec64_new(-9, -1), zero, "-0.9");
    test_ceiling(almost_one, one, "almost_one");
    test_ceiling(almost_negative_one, zero, "almost_negative_one");
    test_ceiling(dec64_new(-999999999999999, -15), zero, "-0.9...");
    test_ceiling(dec64_new(-9999999999999998, -16), zero, "-0.9...8");
}

static void test_all_dec() {
    test_dec(nan, nan, "nan");
    test_dec(nonnan,  nan, "nonnan");
    test_dec(zero, negative_one, "zero");
    test_dec(zip, negative_one, "zip");
    test_dec(one, zero, "1");
    test_dec(three, two, "3");
    test_dec(ten, nine, "10");
    test_dec(negative_one, negative_two, "-1");
    test_dec(negative_three, negative_four, "-3");
    test_dec(negative_maxint, negative_maxint_minus, "negative_maxint");
}

static void test_all_divide_wide() {
    /* Quotients of coefficients that need the full width of the dividend. */
    static const int64 table[][6] = {
        {3, 0, 3, 0, 10000000000000000, -16},
        {-3, 0, 7, 0, -4285714285714286, -16},
        {3, 0, 4294967295, 0, 6984919311242392, -25},
        {3, 0, -4294967297, 0, -6984919307989786, -25},
        {3, 0, 34359738368, 0, 8731149137020111, -26},
        {-3, 0, 3602879701896396, 0, -8326672684688676, -31},
        {3, 0, 18014398509481984, 0, 16653345369377348, -32},
        {3, 0, -36028797018963967, 0, -8326672684688674, -32},
        {-7, -1, -3, 0, 23333333333333333, -17},
        {7, -1, 7, -2, 10000000000000000, -15},
        {7, 0, 4294967295, -1, 16298145059565582, -24},
        {7, -1, 4294967297, 0, 16298145051976166, -26},
        {-7, -1, 34359738368, 0, -20372681319713593, -27},
        {7, 0, -3602879701896396, 2, -19428902930940244, -33},
        {7, -1, 12345678901234567, 3, 5670000051030001, -35},
        {7, -1, 18014398509481984, -3, 3885780586188048, -29},
        {-7, 0, 36028797018963967, 0, -19428902930940240, -32},
        {4294967295, -2, 3, 0, 14316557650000000, -9},
        {4294967295, 0, 7, -2, 6135667564285714, -5},
        {4294967295, -2, -4294967295, 0, -10000000000000000, -18},
        {-4294967295, -2, 4294967297, 0, -9999999995343387, -18},
        {4294967295, 0, 34359738368, 0, 12499999997089617, -17},
        {4294967295, -2, 3602879701896396, 2, 11920928952302570, -26},
        {4294967295, -2, 12345678901234567, 0, 34789235402603121, -25},
        {-4294967295, 0, -18014398509481984, -3, 23841857904605135, -20},
        {4294967295, -2, 36028797018963967, 0, 11920928952302568, -25},
        {4294967297, 0, 3, 0, 14316557656666667, -7},
        {4294967297, -3, 7, -2, 6135667567142857, -8},
        {-4294967297, -3, 4294967295, -1, -10000000004656613, -18},
        {4294967297, 0, 4294967297, 0, 10000000000000000, -16},
        {4294967297, -3, -34359738368, 0, -12500000002910383, -20},
        {4294967297, -3, 3602879701896396, 2, 11920928957853685, -27},
        {-4294967297, 0, 12345678901234567, 3, -34789235418803121, -26},
        {4294967297, -3, 18014398509481984, -3, 23841857915707365, -23},
        {4294967297, -3, 36028797018963967, 0, 11920928957853683, -26},
        {34359738368, -4, 3, 0, 11453246122666667, -10},
        {-34359738368, -4, -7, 0, 4908534052571429, -10},
        {34359738368, 0, 4294967295, 0, 8000000001862645, -15},
        {34359738368, -4, 4294967297, 0, 7999999998137355, -19},
        {34359738368, -4, 34359738368, 0, 10000000000000000, -20},
        {-34359738368, 0, 3602879701896396, 0, -9536743164062502, -21},
        {34359738368, -4, -12345678901234567, 0, -27831388328562497, -26},
        {34359738368, -4, 18014398509481984, 0, 19073486328125000, -26},
        {34359738368, 0, 36028797018963967, 0, 9536743164062500, -22},
        {-3602879701896396, 0, 3, 0, -12009599006321320, -1},
        {3602879701896396, 0, 7, -2, 5146971002709137, 1},
        {3602879701896396, 0, 4294967295, -1, 8388608001953123, -9},
        {3602879701896396, 0, -4294967297, 0, -8388607998046873, -10},
        {-3602879701896396, 0, 34359738368, 0, -10485759999999998, -11},
        {3602879701896396, 0, 3602879701896396, 2, 10000000000000000, -18},
        {3602879701896396, 0, 12345678901234567, 3, 29183325848010742, -20},
        {3602879701896396, 0, 18014398509481984, -3, 19999999999999996, -14},
        {-3602879701896396, 0, -36028797018963967, 0, 9999999999999998, -17},
        {12345678901234567, 0, -3, 0, -4115226300411522, 0},
        {12345678901234567, -1, 7, -2, 17636684144620810, 0},
        {12345678901234567, -1, 4294967295, 0, 28744523655877028, -11},
        {-12345678901234567, 0, 4294967297, 0, -28744523642491816, -10},
        {12345678901234567, -1, 34359738368, 0, 35930654561480528, -12},
        {12345678901234567, -1, -3602879701896396, 2, -34266142426949058, -19},
        {12345678901234567, 0, 12345678901234567, 0, 10000000000000000, -16},
        {-12345678901234567, -1, 18014398509481984, -3, -6853228485389810, -14},
        {12345678901234567, -1, 36028797018963967, 0, 34266142426949051, -18},
        {18014398509481984, -2, 3, 0, 6004799503160661, -2},
        {18014398509481984, -2, 7, -2, 25734855013545691, -1},
        {-18014398509481984, 0, -4294967295, -1, 4194304000976563, -8},
        {18014398509481984, -2, 4294967297, 0, 4194303999023438, -11},
        {18014398509481984, -2, 34359738368, 0, 5242880000000000, -12},
        {18014398509481984, 0, 3602879701896396, 2, 5000000000000001, -17},
        {-18014398509481984, -2, 12345678901234567, 3, -14591662924005374, -21},
        {18014398509481984, -2, -18014398509481984, -3, -10000000000000000, -15},
        {18014398509481984, 0, 36028797018963967, 0, 5000000000000000, -16},
        {36028797018963967, -3, 3, 0, 12009599006321322, -3},
        {-36028797018963968, 0, 7, 0, -5146971002709138, 0},
        {36028797018963967, -3, 4294967295, 0, 8388608001953125, -12},
        {36028797018963967, -3, 4294967297, 0, 8388607998046875, -12},
        {36028797018963967, 0, -34359738368, 0, -10485760000000000, -10},
        {-36028797018963967, -3, 3602879701896396, 0, -10000000000000002, -18},
        {36028797018963967, -3, 12345678901234567, 0, 29183325848010748, -19},
        {36028797018963967, 0, 18014398509481984, 0, 19999999999999999, -16},
        {36028797018963967, -3, 36028797018963967, 0, 10000000000000000, -19},
        {36028797018963967, -3, 50000000000000, 0, 7205759403792793, -16},
        {-46678288, -2, 30759689280369742, 22, -15175149389363049, -49},
        {-802271158, 4, 1060968694011, -122, -7561685491086527, 107},
        {36028797018963967, -1, -158336485540024, -15, -22754576682742320, 0},
        {36028797018963967, 2, 20329137707517142, -34, 17722737450709251, 20},
        {-99620558110762, 2, 36028797018963955, 105, -27650259335144099, -122},
        {-36028797018963968, 0, 4642435829085254, 2, -7760752834372098, -17},
        {2340197, 7, -27756539011479572, -92, -8431155624381481, 73},
        {2668, 70, -19132385224254126, 122, -13944941881150167, -81},
    };
    int at;
    for (at = 0; at < (int)(sizeof table / sizeof table[0]); at += 1) {
        test_divide(
            dec64_new(table[at][0], table[at][1]),
            dec64_new(table[at][2], table[at][3]),
            dec64_new(table[at][4], table[at][5]),
            "table"
        );
    }
}

static void test_all_divide() {
    test_divide(six, three, dec64_new(20000000000000000, -16), "6 / 3");
    test_divide(nonnan, two, nan, "nonnan / 2");
    test_divide(nan, two, nan, "nan / 2");
    test_divide(zero, two, zero, "0 / 2");
    test_divide(zip, two, zero, "zip / 2");
    test_divide(one, two, half, "1 / 2");
    test_divide(two, two, one, "two");
    test_divide(four, two, two, "4 / 2");
    test_divide(ten, two, five, "10 / 2");
    test_divide(minnum, two, minnum, "minnum / 2");
    test_divide(dec64_new(-2, 0), two, dec64_new(-1, 0), "-2 / 2");
    test_divide(dec64_new(-1, 0), two, dec64_new(-5, -1), "-1 / 2");
    test_divide(nan, nan, nan, "nan / nan");
    test_divide(dec64_new(4195835, 0), dec64_new(3145727, 0), dec64_new(13338204491362410, -16), "4195835 / 3145727");
    test_divide(nan, three, nan, "nan / 3");
    test_divide(nonnan, nonnan, nan, "nonnan / nonnan");
    test_divide(nonnan, one, nan, "nonnan / 1");
    test_divide(zero, nan, zero, "0 / nan");
    test_divide(zero, nonnan, zero, "0 / nonnan");
    test_divide(zero, zip, zero, "0 / zip");
    test_divide(zip, nan, zero, "zip / nan");
    test_divide(zip, nonnan, zero, "zip / nonnan");
    test_divide(zip, zero, zero, "zip / 0");
    test_divide(zip, zip, zero, "zip / zip");
    test_divide(zero, one, zero, "0 / 1");
    test_divide(zero, zero, zero, "0 / 0");
    test_divide(one, zero, nan, "1 / 0");
    test_divide(one, negative_one, dec64_new(-10000000000000000, -16), "1 / -1");
    test_divide(negative_one, one, dec64_new(-10000000000000000, -16), "-1 / 1");
    test_divide(one, three, dec64_new(33333333333333333, -17), "1 / 3");
    test_divide(two, three, dec64_new(6666666666666667, -16), "2 / 3");
    test_divide(two, dec64_new(30000000000000000, -16), dec64_new(6666666666666667, -16), "2 / 3 alias");
    test_divide(dec64_new(20000000000000000, -16), three, dec64_new(6666666666666667, -16), "2 / 3 alias");
    test_divide(dec64_new(20000000000000000, -16), dec64_new(30000000000000000, -16), dec64_new(6666666666666667, -16), "2 / 3 alias");
    test_divide(five, three, dec64_new(16666666666666667, -16), "5 / 3");
    test_divide(five, dec64_new(-30000000000000000, -16), dec64_new(-16666666666666667, -16), "5 / -3");
    test_divide(dec64_new(-50000000000000000, -16), three, dec64_new(-16666666666666667, -16), "-5 / 3");
    test_divide(dec64_new(-50000000000000000, -16), dec64_new(-30000000000000000, -16), dec64_new(16666666666666667, -16), "-5 / -3");
    test_divide(six, nan, nan, "6 / nan");
    test_divide(zero, nine, zero, "0 / 9");
    test_divide(one, nine, dec64_new(11111111111111111, -17), "1 / 9");
    test_divide(two, nine, dec64_new(22222222222222222, -17), "2 / 9");
    test_divide(three, nine, dec64_new(33333333333333333, -17), "3 / 9");
    test_divide(four, nine, dec64_new(4444444444444444, -16), "4 / 9");
    test_divide(five, nine, dec64_new(5555555555555556, -16), "5 / 9");
    test_divide(six, nine, dec64_new(6666666666666667, -16), "6 / 9");
    test_divide(seven, nine, dec64_new(7777777777777778, -16), "7 / 9");
    test_divide(eight, nine, dec64_new(8888888888888889, -16), "8 / 9");
    test_divide(nine, nine, one, "9 / 9");
    test_divide(zero, negative_nine, zero, "0 / -9");
    test_divide(one, negative_nine, dec64_new(-11111111111111111, -17), "1 / -9");
    test_divide(two, negative_nine, dec64_new(-22222222222222222, -17), "2 / -9");
    test_divide(three, negative_nine, dec64_new(-33333333333333333, -17), "3 / -9");
    test_divide(four, negative_nine, dec64_new(-4444444444444444, -16), "4 / -9");
    test_divide(five, negative_nine, dec64_new(-5555555555555556, -16), "5 / -9");
    test_divide(six, negative_nine, dec64_new(-6666666666666667, -16), "6 / -9");
    test_divide(seven, negative_nine, dec64_new(-7777777777777778, -16), "7 / -9");
    test_divide(eight, negative_nine, dec64_new(-8888888888888889, -16), "8 / -9");
    test_divide(nine, negative_nine, negative_one, "9 / -9");
    test_divide(pi, negative_pi, dec64_new(-10000000000000000, -16), "pi / -pi");
    test_divide(negative_pi, pi, dec64_new(-10000000000000000, -16), "-pi / pi");
    test_divide(negative_pi, negative_pi, dec64_new(10000000000000000, -16), "-pi / -pi");
    test_divide(dec64_new(-16, 0), ten, dec64_new(-16, -1), "-16 / 10");
    test_divide(maxint, epsilon, dec64_new(36028797018963967, 16), "maxint / epsilon");
    test_divide(one, maxint, one_over_maxint, "1 / maxint");
    test_divide(one, one_over_maxint, maxint, "1 / 1/maxint");
    test_divide(dec64_new(566, 5), dec64_new(-17555947181576, -1), dec64_new(-32239787130026561, -21), "566e5 / -17555947181576e-1");
    test_divide(one, dec64_new(-30581496651496846, 0), dec64_new(-32699511452820079, -33), "1 / -30581496651496846");
    test_divide(dec64_new(-32, 4), dec64_new(977535907, 0), dec64_new(-32735370405171214, -20), "-32e4 / 977535907");
    test_divide(dec64_new(-275, 2), dec64_new(-8101047147338, -10), dec64_new(33946228802083304, -15), "-275e2 / -8101047147338e-10");
    test_divide(three, dec64_new(12345678901234567, 0), dec64_new(24300000218700004, -32), "3 / 12345678901234567");
    test_divide(dec64_new(159819398, -2), dec64_new(7402217748, 3), dec64_new(21590745292947035, -23), "159819398e-2 / 7402217748e3");
    test_divide(dec64_new(663569040638037, -1), dec64_new(-197, 4), dec64_new(-33683707646600863, -9), "663569040638037e-1 / -197e4");
    test_divide(dec64_new(329380, 1), dec64_new(14865, 3), dec64_new(22158089471913892, -17), "329380e1 / 14865e3");
    test_divide(one, negative_maxint, dec64_new(-27755575615628914, -33), "one / -maxint");
    test_divide(maxnum, epsilon, nan, "maxnum / epsilon");
    test_divide(maxnum, maxnum, dec64_new(10000000000000000, -16), "maxnum / maxnum");
    test_divide(dec64_new(10, -1), maxint, one_over_maxint, "one / maxint alias 1");
    test_divide(dec64_new(100, -2), maxint, one_over_maxint, "one / maxint alias 2");
    test_divide(dec64_new(1000, -3), maxint, one_over_maxint, "one / maxint alias 3");
    test_divide(dec64_new(10000, -4), maxint, one_over_maxint, "one / maxint alias 4");
    test_divide(dec64_new(100000, -5), maxint, one_over_maxint, "one / maxint alias 5");
    test_divide(dec64_new(1000000, -6), maxint, one_over_maxint, "one / maxint alias 6");
    test_divide(dec64_new(10000000, -7), maxint, one_over_maxint, "one / maxint alias 7");
    test_divide(dec64_new(100000000, -8), maxint, one_over_maxint, "one / maxint alias 8");
    test_divide(dec64_new(1000000000, -9), maxint, one_over_maxint, "one / maxint alias 9");
    test_divide(dec64_new(10000000000, -10), maxint, one_over_maxint, "one / maxint alias 10");
    test_divide(dec64_new(100000000000, -11), maxint, one_over_maxint, "one / maxint alias 11");
    test_divide(dec64_new(1000000000000, -12), maxint, one_over_maxint, "one / maxint alias 12");
    test_divide(dec64_new(10000000000000, -13), maxint, one_over_maxint, "one / maxint alias 13");
    test_divide(dec64_new(100000000000000, -14), maxint, one_over_maxint, "one / maxint alias 14");
    test_divide(dec64_new(1000000000000000, -15), maxint, one_over_maxint, "one / maxint alias 15");
    test_divide(dec64_new(10000000000000000, -16), maxint, one_over_maxint, "one / maxint alias 16");
    test_divide(minnum, two, minnum, "minnum / 2");
    test_divide(one, 0x1437EEECD800000LL, dec64_new(28114572543455208, -31), "1/17!");
    test_divide(one, 0x52D09F700003LL, dec64_new(28114572543455208, -31), "1/17!");
    test_divide(one, dec64_new(33, 0), dec64_new(30303030303030303, -18), "1 / 33");
    test_divide(dec64_new(-1, 0), dec64_new(35, 0), dec64_new(-28571428571428571, -18), "-1 / 35");
    test_divide(dec64_new(17997, 0), dec64_new(97, 0), dec64_new(18553608247422680, -14), "17997 / 97");
}

static void test_all_floor() {
    test_floor(nan, nan, "nan");
    test_floor(nonnan, nan, "nonnan");
    test_floor(zero, zero, "zero");
    test_floor(zip, zero, "zero");
    test_floor(minnum, zero, "minnum");
    test_floor(epsilon, zero, "epsilon");
    test_floor(negative_epsilon, negative_one, "negative_epsilon");
    test_floor(cent, zero, "cent");
    test_floor(half, zero, "half");
    test_floor(one, one, "one");
    test_floor(negative_one, negative_one, "negative_one");
    test_floor(dec64_new(10000000000000001, -16), one, "1.0000000000000001");
    test_floor(dec64_new(-10000000000000001, -16), dec64_new(-2, 0), "-1.0000000000000001");
    test_floor(dec64_new(20000000000000000, -16), two, "two");
    test_floor(e, two, "e");
    test_floor(pi, three, "pi");
    test_floor(negative_pi, dec64_new(-4, 0), "-pi");
    test_floor(maxint, maxint, "maxint");
    test_floor(maxnum, maxnum, "maxnum");
    test_floor(negative_maxint, negative_maxint, "negative_maxint");
    test_floor(dec64_new(11111111111111111, -17), zero, "0.1...");
    test_floor(dec64_new(22222222222222222, -17), zero, "0.2...");
    test_floor(dec64_new(33333333333333333, -17), zero, "0.3...");
    test_floor(dec64_new(4444444444444444, -16), zero, "0.4...");
    test_floor(dec64_new(5555555555555556, -16), zero, "0.5...");
    test_floor(dec64_new(6666666666666667, -16), zero, "0.6...");
    test_floor(dec64_new(7777777777777778, -16), zero, "0.7...");
    test_floor(dec64_new(8888888888888889, -16), zero, "0.8...");
    test_floor(dec64_new(9999999999999999, -16), zero, "0.9...");
    test_floor(dec64_new(10000000000000000, -16), one, "1");
    test_floor(dec64_new(-12500000000000000, -16), dec64_new(-2, 0), "-1.25");
    test_floor(dec64_new(-1500000000000000, -15), dec64_new(-2, 0), "-1.5");
    test_floor(dec64_new(-1560000000000000, -15), dec64_new(-2, 0), "-1.56");
    test_floor(dec64_new(-11111111111111111, -17), negative_one, "-0.1...");
    test_floor(dec64_new(-22222222222222222, -17), negative_one, "-0.2...");
    test_floor(dec64_new(-33333333333333333, -17), negative_one, "-0.3...");
    test_floor(dec64_new(-4444444444444444, -16), negative_one, "-0.4...");
    test_floor(dec64_new(-5555555555555556, -16), negative_one, "-0.5...");
    test_floor(dec64_new(-6666666666666667, -16), negative_one, "-0.6...");
    test_floor(dec64_new(-7777777777777778, -16), negative_one, "-0.7...");
    test_floor(dec64_new(-8888888888888889, -16), negative_one, "-0.8...");
    test_floor(dec64_new(-9999999999999999, -16), negative_one, "-0.9...");
    test_floor(dec64_new(-10000000000000000, -16), negative_one, "-1.0...");
    test_floor(dec64_new(449, -2), four, "4.49");
    test_floor(dec64_new(-449, -2), dec64_new(-5, 0), "-4.49");
    test_floor(dec64_new(450, -2), four, "4.50");
    test_floor(dec64_new(-450, -2), dec64_new(-5, 0), "-4.50");
    test_floor(dec64_new(-400, -2), dec64_new(-4, 0), "-4.00");
    test_floor(dec64_new(-400, -3), negative_one, "-0.400");
    test_floor(dec64_new(-1, -127), negative_one, "-1e-127");
    test_floor(dec64_new(-1, -13), negative_one, "-1e-13");
    test_floor(dec64_new(1, -12), zero, "1e-12");
    test_floor(dec64_new(-1, -12), negative_one, "-1e-12");
    test_floor(dec64_new(-1, -11), negative_one, "-1e-11");
    test_floor(dec64_new(-11, -11), negative_one, "-11e-11");
    test_floor(dec64_new(-111, -11), negative_one, "-111e-11");
    test_floor(dec64_new(-22, -11), negative_one, "-22e-11");
    test_floor(dec64_new(-1, -1), negative_one, "-1e-1");
    test_floor(dec64_new(-10, -3), negative_one, "-10e-3");
    test_floor(dec64_new(9, -1), zero, "0.9");
    test_floor(dec64_new(-9, -1), negative_one, "-0.9");
    test_floor(almost_one, zero, "almost_one");
    test_floor(almost_negative_one, negative_one, "almost_negative_one");
    test_floor(dec64_new(-999999999999999, -15), negative_one, "-0.9...");
    test_floor(dec64_new(-9999999999999998, -16), negative_one, "-0.9...8");
}

static void test_all_inc() {
    test_inc(nan, nan, "nan");
    test_inc(nonnan, nan, "nonnan");
    test_inc(negative_one, zero, "-1");
    test_inc(zip, one, "zip");
    test_inc(zero, one, "0");
    test_inc(one, two, "1");
    test_inc(three, four, "3");
    test_inc(nine, ten, "9");
    test_inc(cent, dec64_new(101, -2), "cent");
    test_inc(epsilon, dec64_new(10000000000000001, -16), "epsilon");
    test_inc(dec64_new(9999999999999999, 0), dec64_new(10000000000000000, 0), "9999999999999999");
    test_inc(maxint, maxint_plus, "maxint");
    test_inc(maxnum, maxnum, "insignificance");
    test_inc(almost_negative_one, epsilon, "almost_negative_one");
}

static void test_all_integer_divide() {
    test_integer_divide(nan, three, nan, "nan / 3");
    test_integer_divide(six, nan, nan, "6 / nan");
    test_integer_divide(nan, nan, nan, "nan / nan");
    test_integer_divide(nonnan, one, nan, "nonnan / 1");
    test_integer_divide(zip, zero, zero, "zip / zero");
    test_integer_divide(zero, zip, zero, "zero / zip");
    test_integer_divide(zip, zip, zero, "zip / zip");
    test_integer_divide(zero, nan, zero, "0 / nan");
    test_integer_divide(zero, nonnan, zero, "0 / nonnan");
    test_integer_divide(zip, nan, zero, "zip / nan");
    test_integer_divide(zip, nonnan, zero, "zip / nonnan");
    test_integer_divide(nonnan, nonnan, nan, "nonnan / nonnan");
    test_integer_divide(zero, one, zero, "0 / 1");
    test_integer_divide(zero, zero, zero, "0 / 0");
    test_integer_divide(one, one, one, "1 / 1");
    test_integer_divide(one, zero, nan, "1 / 0");
    test_integer_divide(one, negative_one, negative_one, "1 / -1");
    test_integer_divide(negative_one, one, negative_one, "-1 / 1");
    test_integer_divide(pi, negative_pi, negative_one, "pi / -pi");
    test_integer_divide(negative_pi, pi, negative_one, "-pi / pi");
    test_integer_divide(negative_pi, negative_pi, one, "-pi / -pi");
    test_integer_divide(six, three, two, "6 / 3");
    test_integer_divide(maxnum, maxnum, one, "maxnum / maxnum");
    test_integer_divide(one, two, zero, "1 / 2");
    test_integer_divide(one, three, zero, "1 / 3");
    test_integer_divide(two, three, zero, "2 / 3");
    test_integer_divide(two, dec64_new(30000000000000000, -16), zero, "2 / 3");
    test_integer_divide(dec64_new(20000000000000000, -16), three, zero, "2 / 3");
    test_integer_divide(three, three, one, "3 / 3");
    test_integer_divide(three, dec64_new(30000000000000000, -16), one, "3 / 3");
    test_integer_divide(four, three, one, "4 / 3");
    test_integer_divide(dec64_new(40000000000000000, -16), dec64_new(30000000000000000, -16), one, "4 / 3");
    test_integer_divide(five, three, one, "5 / 3");
    test_integer_divide(five, dec64_new(-3, 0), dec64_new(-2, 0), "5 / -3");
    test_integer_divide(five, dec64_new(-30000000000000000, -16), dec64_new(-2, 0), "5 / -3 alias");
    test_integer_divide(dec64_new(-5, 0), three, dec64_new(-2, 0), "-5 / 3");
    test_integer_divide(dec64_new(-5, 0), dec64_new(-3, 0), one, "-5 / -3");
    test_integer_divide(dec64_new(-5, 0), dec64_new(-30000000000000000, -16), one, "-5 / -3");
    test_integer_divide(dec64_new(-50000000000000000, -16), dec64_new(-30000000000000000, -16), one, "-5 / -3");
    test_integer_divide(dec64_new(-50000000000000000, -16), three, dec64_new(-2, 0), "-5 / 3");
    test_integer_divide(dec64_new(-16, 0), ten, dec64_new(-2, 0), "-16 / 10");
    test_integer_divide(negative_maxint, negative_one, two_55, "-maxint / -1");
    test_integer_divide(maxint, negative_one, dec64_new(-36028797018963967, 0), "maxint / -1");
    test_integer_divide(maxnum, epsilon, nan, "maxnum / epsilon");
    test_integer_divide(maxint, epsilon, dec64_new(36028797018963967, 16), "maxint / epsilon");
    test_integer_divide(dec64_new(10, -1), maxint, zero, "one / maxint");
    test_integer_divide(negative_one, dec64_new(65536, 0), negative_one, "-1 / 65536");
    test_integer_divide(dec64_new(-65537, 0), dec64_new(65536, 0), negative_two, "-65537 / 65536");
    test_integer_divide(dec64_new(25272024762369463, 0), dec64_new(-33, 0), dec64_new(-765818932193015, 0), "25272024762369463 / -33");
    test_integer_divide(dec64_new(-25272024762369463, 0), dec64_new(33, 0), dec64_new(-765818932193015, 0), "-25272024762369463 / 33");
    test_integer_divide(dec64_new(-20111438870874711, 0), dec64_new(-4, 0), dec64_new(5027859717718677, 0), "-20111438870874711 / -4");
    test_integer_divide(dec64_new(36028797018963967, -1), dec64_new(2, -1), dec64_new(18014398509481983, 0), "maxint e-1 / 2e-1");
}

static void test_all_is_equal() {
    test_is_equal(nan, nan, true, "nan = nan");
    test_is_equal(nan, zero, false, "nan = zero");
    test_is_equal(nan, nonnan, true, "nan = nonnan");
    test_is_equal(nonnan, nonnan, true, "nonnan = nonnan");
    test_is_equal(nonnan, nan, true, "nonnan = nan");
    test_is_equal(nonnan, one, false, "nonnan = 1");
    test_is_equal(zero, nan, false, "zero = nan");
    test_is_equal(zero, nonnan, false, "0 = nonnan");
    test_is_equal(zero, zip, true, "zero = zip");
    test_is_equal(zero, minnum, false, "zero = minnum");
    test_is_equal(zero, one, false, "zero = one");
    test_is_equal(zip, zero, true, "zip = zero");
    test_is_equal(zip, zip, true, "zip = zip");
    test_is_equal(one, negative_one, false, "1 = -1");
    test_is_equal(two, two, true, "2 = 2");
    test_is_equal(two, dec64_new(2, -16), false, "2 = 2e-16");
    test_is_equal(pi, three, false, "pi = 3");
    test_is_equal(maxint, maxnum, false, "maxint = maxnum");
    test_is_equal(negative_maxint, maxint, false, "-maxint = maxint");
    test_is_equal(negative_maxint, negative_one, false, "-maxint = -1");
    test_is_equal(0x1437EEECD800000LL, 0x52D09F700003LL, true, "17!");
    test_is_equal(two_55, maxint_plus, true, "two_55");
    test_is_equal(dec64_new(1, 16), dec64_new(10000000000000000LL, 0), true, "1e16 = 10^16");
    test_is_equal(dec64_new(10000000000000000LL, 0), dec64_new(1, 16), true, "10^16 = 1e16");
    test_is_equal(dec64_new(-1, 16), dec64_new(-10000000000000000LL, 0), true, "-1e16 = -10^16");
    test_is_equal(dec64_new(-1, 0), dec64_new(-100, -2), true, "-1 = -100e-2");
    test_is_equal(dec64_new(-1, 0), dec64_new(-101, -2), false, "-1 = -101e-2");
    test_is_equal(dec64_new(-3602879701896396LL, 1), dec64_new(-36028797018963960LL, 0), true, "large neg equal");
    test_is_equal(dec64_new(-36028797018963968LL, 0), dec64_new(-36028797018963968LL, 1), false, "min coeff diff exp");
    test_is_equal(0x000000000000007FLL, 0x0000000000000081LL, true, "0e127 = 0e-127");
    test_is_equal(dec64_new(1, 127), dec64_new(1, -127), false, "1e127 = 1e-127");
}

static void test_all_is_false() {
    test_is_false(false, true, "false");
    test_is_false(true, false, "true");
    test_is_false(nan, false, "nan");
    test_is_false(nonnan, false, "nonnan");
    test_is_false(zip, false, "zip");
    test_is_false(almost_one, false, "almost 1");
    test_is_false(two, false, "2");
    test_is_false(negative_one, false, "-1");
    test_is_false(negative_maxint, false, "-maxint");
    test_is_false(negative_maxnum, false, "-maxnum");
}

static void test_all_is_integer() {
    test_is_integer(nan, false, "nan");
    test_is_integer(nonnan, false, "nonnan");
    test_is_integer(zero, true, "zero");
    test_is_integer(zip, true, "zip");
    test_is_integer(0x9C, true, "zero e-100");
    test_is_integer(0xEF, true, "zero e-17");
    test_is_integer(0x19C, false, "1e-100");
    test_is_integer(minnum, false, "minnum");
    test_is_integer(epsilon, false, "epsilon");
    test_is_integer(cent, false, "cent");
    test_is_integer(half, false, "half");
    test_is_integer(one, true, "one");
    test_is_integer(negative_one, true, "negative_one");
    test_is_integer(dec64_new(10000000000000001, -16), false, "1.0000000000000001");
    test_is_integer(dec64_new(-10000000000000001, -16), false, "-1.0000000000000001");
    test_is_integer(dec64_new(20000000000000000, -16), true, "two");
    test_is_integer(e, false, "e");
    test_is_integer(pi, false, "pi");
    test_is_integer(negative_pi, false, "-pi");
    test_is_integer(maxint, true, "maxint");
    test_is_integer(maxnum, true, "maxnum");
    test_is_integer(negative_maxint, true, "negative_maxint");
    test_is_integer(dec64_new(11111111111111111, -17), false, "0.1...");
    test_is_integer(dec64_new(22222222222222222, -17), false, "0.2...");
    test_is_integer(dec64_new(33333333333333333, -17), false, "0.3...");
    test_is_integer(dec64_new(4444444444444444, -16), false, "0.4...");
    test_is_integer(dec64_new(5555555555555556, -16), false, "0.5...");
    test_is_integer(dec64_new(6666666666666667, -16), false, "0.6...");
    test_is_integer(dec64_new(7777777777777778, -16), false, "0.7...");
    test_is_integer(dec64_new(8888888888888889, -16), false, "0.8...");
    test_is_integer(dec64_new(9999999999999999, -16), false, "0.9...");
    test_is_integer(dec64_new(10000000000000000, -16), true, "1");
    test_is_integer(dec64_new(-12500000000000000, -16), false, "-1.25");
    test_is_integer(dec64_new(-1500000000000000, -15), false, "-1.5");
    test_is_integer(dec64_new(-1560000000000000, -15), false, "-1.56");
    test_is_integer(dec64_new(-11111111111111111, -17), false, "-0.1...");
    test_is_integer(dec64_new(-22222222222222222, -17), false, "-0.2...");
    test_is_integer(dec64_new(-33333333333333333, -17), false, "-0.3...");
    test_is_integer(dec64_new(-4444444444444444, -16), false, "-0.4...");
    test_is_integer(dec64_new(-5555555555555556, -16), false, "-0.5...");
    test_is_integer(dec64_new(-6666666666666667, -16), false, "-0.6...");
    test_is_integer(dec64_new(-7777777777777778, -16), false, "-0.7...");
    test_is_integer(dec64_new(-8888888888888889, -16), false, "-0.8...");
    test_is_integer(dec64_new(-9999999999999999, -16), false, "-0.9...");
    test_is_integer(dec64_new(-10000000000000000, -16), true, "-1.0...");
    test_is_integer(dec64_new(449, -2), false, "4.49");
    test_is_integer(dec64_new(-449, -2), false, "-4.49");
    test_is_integer(dec64_new(450, -2), false, "4.50");
    test_is_integer(dec64_new(-450, -2), false, "-4.50");
    test_is_integer(dec64_new(-400, -2), true, "-4.00");
    test_is_integer(dec64_new(-400, -3), false, "-0.400");
    test_is_integer(dec64_new(-1, -127), false, "-1e-127");
    test_is_integer(dec64_new(-1, -13), false, "-1e-13");
    test_is_integer(dec64_new(1, -12), false, "1e-12");
    test_is_integer(dec64_new(-1, -12), false, "-1e-12");
    test_is_integer(dec64_new(-1, -11), false, "-1e-11");
    test_is_integer(dec64_new(-11, -11), false, "-11e-11");
    test_is_integer(dec64_new(-111, -11), false, "-111e-11");
    test_is_integer(dec64_new(-22, -11), false, "-22e-11");
    test_is_integer(dec64_new(-1, -1), false, "-1e-1");
    test_is_integer(dec64_new(-10, -3), false, "-10e-3");
    test_is_integer(dec64_new(9, -1), false, "0.9");
    test_is_integer(dec64_new(-9, -1), false, "-0.9");
    test_is_integer(almost_one, false, "almost_one");
    test_is_integer(almost_negative_one, false, "almost_negative_one");
    test_is_integer(dec64_new(-999999999999999, -15), false, "-0.9...");
    test_is_integer(dec64_new(-9999999999999998, -16), false, "-0.9...8");
}

static void test_all_is_less() {
    test_is_less(nan, nan, false, "nan < nan");
    test_is_less(nan, nonnan, false, "nan < nonnan");
    test_is_less(nan, zero, false, "nan < zero");
    test_is_less(nonnan, nan, false, "nonnan < nan");
    test_is_less(nonnan, nonnan, false, "nonnan < nonnan");
    test_is_less(nonnan, one, false, "nonnan < 1");
    test_is_less(zero, nan, true, "zero < nan");
    test_is_less(zero, nonnan, true, "0 < nonnan");
    test_is_less(zero, zip, false, "zero < zip");
    test_is_less(zero, minnum, true, "zero < minnum");
    test_is_less(zero, one, true, "zero < one");
    test_is_less(zip, zero, false, "zip < zero");
    test_is_less(zip, zip, false, "zip < zip");
    test_is_less(one, negative_one, false, "1 < -1");
    test_is_less(negative_nine, nine, true, "-9 < 9");
    test_is_less(two, two, false, "2 < 2");
    test_is_less(two, dec64_new(2, -16), false, "2 < 2e-16");
    test_is_less(three, pi, true, "3 < pi");
    test_is_less(four, pi, false, "4 < pi");
    test_is_less(pi, three, false, "pi < 3");
    test_is_less(maxint, maxnum, true, "maxint < maxnum");
    test_is_less(maxnum, maxint, false, "maxnum < maxint");
    test_is_less(negative_maxint, maxint, true, "-maxint < maxint");
    test_is_less(negative_maxint, negative_one, true, "-maxint < -1");
    test_is_less(maxnum, nan, true, "maxnum < nan");
    test_is_less(nine, ten, true, "9 < 10");
    test_is_less(negative_nine, dec64_new(-1, 1), false, "-9 < -1E1");
    test_is_less(almost_negative_one, negative_one, false, "-0.9... < -1");
    test_is_less(almost_one, one, true, "0.9... < 1");
    test_is_less(epsilon, minnum, false, "epsilon < minnum");
    test_is_less(e, two, false, "e < 2");
    test_is_less(e, three, true, "e < 3");
    test_is_less(e, pi, true, "e < pi");
    test_is_less(cent, half, true, "cent < half");
    test_is_less(one_over_maxint, zero, false, "1/maxint < 0");
    test_is_less(one_over_maxint, minnum, false, "1/maxint < minnum");
    test_is_less(googol, maxint, false, "googol < maxint");
    test_is_less(googol, maxnum, true, "googol < maxnum");
    test_is_less(maxint, maxint_plus, true, "maxint < maxint+1");
    test_is_less(negative_pi, pi, true, "-pi < pi");
    test_is_less(negative_three, negative_pi, false, "-3 < -pi");
    test_is_less(negative_four, negative_pi, true, "-4 < -pi");
    test_is_less(negative_three, negative_four, false, "-3 < -4");
    test_is_less(negative_epsilon, zip, true, "-epsilon < zip");
    test_is_less(negative_epsilon, negative_minnum, true, "-epsilon < -minnum");
    test_is_less(negative_epsilon, negative_maxint, false, "-epsilon < -maxint");
    test_is_less(negative_maxint_minus, negative_maxint, true, "-maxint < -maxint-1");
    test_is_less(negative_minnum, negative_maxnum, false, "-minnum < -maxnum");
}

static void test_all_is_nan() {
    test_is_nan(nan, true, "nan");
    test_is_nan(nonnan, true, "nonnan");
    test_is_nan(true, true, "true");
    test_is_nan(false, true, "false");
    test_is_nan(zero, false, "zero");
    test_is_nan(zip, false, "zip");
    test_is_nan(one, false, "one");
    test_is_nan(cent, false, "cent");
    test_is_nan(maxnum, false, "maxnum");
    test_is_nan(negative_maxnum, false, "-maxnum");
}

static void test_all_is_zero() {
    test_is_zero(nan, false, "nan");
    test_is_zero(nonnan, false, "nonnan");
    test_is_zero(zero, true, "zero");
    test_is_zero(zip, true, "zip");
    test_is_zero(one, false, "one");
    test_is_zero(cent, false, "cent");
    test_is_zero(maxnum, false, "maxnum");
    test_is_zero(negative_maxnum, false, "-maxnum");
}

static void test_all_modulo() {
    test_modulo(nan, nan, nan, "nan % nan");
    test_modulo(nan, three, nan, "nan % 3");
    test_modulo(nonnan, nonnan, nan, "nonnan % nonnan");
    test_modulo(nonnan, one, nan, "nonnan % 1");
    test_modulo(zero, nan, zero, "0 % nan");
    test_modulo(zero, nonnan, zero, "0 % nonnan");
    test_modulo(zero, zero, zero, "0 % 0");
    test_modulo(zero, zip, zero, "zero % zip");
    test_modulo(zero, one, zero, "0 % 1");
    test_modulo(zero, maxnum, zero, "0 % maxnum");
    test_modulo(zip, nan, zero, "zip % nan");
    test_modulo(zip, nonnan, zero, "zip % nonnan");
    test_modulo(zip, zero, zero, "zip % zero");
    test_modulo(zip, zip, zero, "zip % zip");
    test_modulo(one, negative_one, zero, "1 % -1");
    test_modulo(one, zero, nan, "1 % 0");
    test_modulo(pi, zero, nan, "pi % 0");
    test_modulo(dec64_new(-75, -1), zero, nan, "-7.5 % 0");
    test_modulo(one, one, zero, "1 % 1");
    test_modulo(one, two, one, "1 % 2");
    test_modulo(one, three, one, "1 % 3");
    test_modulo(one, maxint, one, "one % maxint");
    test_modulo(dec64_new(10, -1), maxint, dec64_new(10, -1), "one % maxint");
    test_modulo(negative_one, one, zero, "-1 % 1");
    test_modulo(two, three, two, "2 % 3");
    test_modulo(dec64_new(20000000000000000, -16), three, two, "2 % 3");
    test_modulo(two, dec64_new(30000000000000000, -16), two, "2 % 3 alias");
    test_modulo(three, three, zero, "3 % 3");
    test_modulo(pi, e, dec64_new(4233108251307480, -16), "pi % e");
    test_modulo(pi, pi, zero, "pi % pi");
    test_modulo(pi, negative_pi, zero, "pi % -pi");
    test_modulo(negative_pi, pi, zero, "-pi % pi");
    test_modulo(negative_pi, negative_pi, zero, "-pi % -pi");
    test_modulo(four, three, one, "4 % 3");
    test_modulo(dec64_new(40000000000000000, -16), dec64_new(3000000000000000, -15), one, "4 % 3");
    test_modulo(dec64_new(40000000000000000, -16), dec64_new(30000000000000000, -16), one, "4 % 3");
    test_modulo(five, three, two, "5 % 3");
    test_modulo(five, dec64_new(-30000000000000000, -16), negative_one, "5 % -3 alias");
    test_modulo(five, dec64_new(-3, 0), dec64_new(-1, 0), "5 % -3");
    test_modulo(dec64_new(-5, 0), three, one, "-5 % 3");
    test_modulo(dec64_new(-5, 0), dec64_new(-3, 0), dec64_new(-2, 0), "-5 % -3");
    test_modulo(dec64_new(-5, 0), dec64_new(-30000000000000000, -16), dec64_new(-2, 0), "-5 % -3");
    test_modulo(dec64_new(-50000000000000000, -16), three, one, "-5 % 3");
    test_modulo(dec64_new(-50000000000000000, -16), dec64_new(-30000000000000000, -16), dec64_new(-2, 0), "-5 % -3");
    test_modulo(six, nan, nan, "6 % nan");
    test_modulo(six, three, zero, "6 % 3");
    test_modulo(maxint, epsilon, zero, "maxint % epsilon");
    test_modulo(maxnum, epsilon, nan, "maxnum % epsilon");
    test_modulo(maxnum, maxnum, zero, "maxnum % maxnum");
    test_modulo(dec64_new(25272024762369463, 0), dec64_new(-33, 0), dec64_new(-32, 0), "25272024762369463 % -33");
    test_modulo(dec64_new(-25272024762369463, 0), dec64_new(33, 0), dec64_new(32, 0), "-25272024762369463 % 33");
    test_modulo(dec64_new(34202839070727664, 0), dec64_new(-14054465877771925, 0), dec64_new(-7960558562588111, 0), "34202839070727664 % -14054465877771925");
    test_modulo(dec64_new(-36028797018963968, 10), dec64_new(-1, 10), zero, "-36028797018963968e10 % -1e10");
    test_modulo(dec64_new(36028797018963967, 20), dec64_new(-67, 20), dec64_new(-38, 20), "36028797018963967e20 % -67e20");
    test_modulo(dec64_new(132214064, 2), dec64_new(-36028797018963968, 2), dec64_new(-36028796886749904, 2), "132214064e2 % -36028797018963968e2");
    test_modulo(dec64_new(51, -1), dec64_new(-30000000000000000, 1), dec64_new(-29999999999999999, 1), "51e-1 % -30000000000000000e1");
    test_modulo(dec64_new(-51, -1), dec64_new(30000000000000000, 1), dec64_new(29999999999999999, 1), "-51e-1 % 30000000000000000e1");
}

static void test_all_multiply_wide() {
    /* Products that are too wide for one word. */
    static const int64 table[][6] = {
        {3, 0, 3, 0, 9, 0},
        {-3, 0, 7, 0, -21, 0},
        {3, 0, 4294967295, 0, 12884901885, 0},
        {3, 0, -4294967297, 0, -12884901891, 0},
        {3, 0, 34359738368, 0, 103079215104, 0},
        {-3, 0, 3602879701896396, 0, -10808639105689188, 0},
        {3, 0, 18014398509481984, 0, 5404319552844595, 1},
        {3, 0, -36028797018963967, 0, -10808639105689190, 1},
        {-7, -1, -3, 0, 21, -1},
        {7, -1, 7, -2, 49, -3},
        {7, 0, 4294967295, -1, 30064771065, -1},
        {7, -1, 4294967297, 0, 30064771079, -1},
        {-7, -1, 34359738368, 0, -240518168576, -1},
        {7, 0, -3602879701896396, 2, -25220157913274772, 2},
        {7, -1, 12345678901234567, 3, 8641975230864197, 3},
        {7, -1, 18014398509481984, -3, 12610078956637389, -3},
        {-7, 0, 36028797018963967, 0, -25220157913274777, 1},
        {4294967295, -2, 3, 0, 12884901885, -2},
        {4294967295, 0, 7, -2, 30064771065, -2},
        {4294967295, -2, -4294967295, 0, -18446744065119617, 1},
        {-4294967295, -2, 4294967297, 0, -18446744073709552, 1},
        {4294967295, 0, 34359738368, 0, 14757395255531667, 4},
        {4294967295, -2, 3602879701896396, 2, 15474250487464370, 9},
        {4294967295, -2, 12345678901234567, 0, 5302428711537400, 8},
        {-4294967295, 0, -18014398509481984, -3, 7737125243732187, 7},
        {4294967295, -2, 36028797018963967, 0, 15474250487464373, 8},
        {4294967297, 0, 3, 0, 12884901891, 0},
        {4294967297, -3, 7, -2, 30064771079, -5},
        {-4294967297, -3, 4294967295, -1, -18446744073709552, -1},
        {4294967297, 0, 4294967297, 0, 18446744082299486, 3},
        {4294967297, -3, -34359738368, 0, -14757395262403615, 1},
        {4294967297, -3, 3602879701896396, 2, 15474250494670130, 8},
        {-4294967297, 0, 12345678901234567, 3, -5302428714006536, 13},
        {4294967297, -3, 18014398509481984, -3, 7737125247335067, 4},
        {4294967297, -3, 36028797018963967, 0, 15474250494670133, 7},
        {34359738368, -4, 3, 0, 103079215104, -4},
        {-34359738368, -4, -7, 0, 240518168576, -4},
        {34359738368, 0, 4294967295, 0, 14757395255531667, 4},
        {34359738368, -4, 4294967297, 0, 14757395262403615, 0},
        {34359738368, -4, 34359738368, 0, 11805916207174113, 1},
        {-34359738368, 0, 3602879701896396, 0, -12379400392853800, 10},
        {34359738368, -4, -12345678901234567, 0, -4241942970217574, 7},
        {34359738368, -4, 18014398509481984, 0, 6189700196426901, 7},
        {34359738368, 0, 36028797018963967, 0, 12379400392853802, 11},
        {-3602879701896396, 0, 3, 0, -10808639105689188, 0},
        {3602879701896396, 0, 7, -2, 25220157913274772, -2},
        {3602879701896396, 0, 4294967295, -1, 15474250487464370, 8},
        {3602879701896396, 0, -4294967297, 0, -15474250494670130, 9},
        {-3602879701896396, 0, 34359738368, 0, -12379400392853800, 10},
        {3602879701896396, 0, 3602879701896396, 2, 12980742146337063, 17},
        {3602879701896396, 0, 12345678901234567, 3, 4447999591938862, 19},
        {3602879701896396, 0, 18014398509481984, -3, 6490371073168533, 13},
        {-3602879701896396, 0, -36028797018963967, 0, 12980742146337066, 16},
        {12345678901234567, 0, -3, 0, -3703703670370370, 1},
        {12345678901234567, -1, 7, -2, 8641975230864197, -2},
        {12345678901234567, -1, 4294967295, 0, 5302428711537400, 9},
        {-12345678901234567, 0, 4294967297, 0, -5302428714006536, 10},
        {12345678901234567, -1, 34359738368, 0, 4241942970217574, 10},
        {12345678901234567, -1, -3602879701896396, 2, -4447999591938862, 17},
        {12345678901234567, 0, 12345678901234567, 0, 15241578753238835, 16},
        {-12345678901234567, -1, 18014398509481984, -3, -22239997959694316, 12},
        {12345678901234567, -1, 36028797018963967, 0, 4447999591938863, 16},
        {18014398509481984, -2, 3, 0, 5404319552844595, -1},
        {18014398509481984, -2, 7, -2, 12610078956637389, -3},
        {-18014398509481984, 0, -4294967295, -1, 7737125243732187, 9},
        {18014398509481984, -2, 4294967297, 0, 7737125247335067, 8},
        {18014398509481984, -2, 34359738368, 0, 6189700196426901, 9},
        {18014398509481984, 0, 3602879701896396, 2, 6490371073168533, 18},
        {-18014398509481984, -2, 12345678901234567, 3, -22239997959694316, 17},
        {18014398509481984, -2, -18014398509481984, -3, -32451855365842673, 11},
        {18014398509481984, 0, 36028797018963967, 0, 6490371073168534, 17},
        {36028797018963967, -3, 3, 0, 10808639105689190, -2},
        {-36028797018963968, 0, 7, 0, -25220157913274778, 1},
        {36028797018963967, -3, 4294967295, 0, 15474250487464373, 7},
        {36028797018963967, -3, 4294967297, 0, 15474250494670133, 7},
        {36028797018963967, 0, -34359738368, 0, -12379400392853802, 11},
        {-36028797018963967, -3, 3602879701896396, 0, -12980742146337066, 13},
        {36028797018963967, -3, 12345678901234567, 0, 4447999591938863, 14},
        {36028797018963967, 0, 18014398509481984, 0, 6490371073168534, 17},
        {36028797018963967, -3, 36028797018963967, 0, 12980742146337068, 14},
    };
    int at;
    for (at = 0; at < (int)(sizeof table / sizeof table[0]); at += 1) {
        test_multiply(
            dec64_new(table[at][0], table[at][1]),
            dec64_new(table[at][2], table[at][3]),
            dec64_new(table[at][4], table[at][5]),
            "table"
        );
    }
}

static void test_all_multiply() {
    test_multiply(dec64_new(4195835, 0), dec64_new(3145727, 0), dec64_new(13198951447045, 0), "4195835 * 3145727");
    test_multiply(dec64_new(4294967296, 0), dec64_new(2147483648, 0), dec64_new(922337203685477581, 1), "4294967296 * 2147483648");
    test_multiply(dec64_new(4294967296, 0), dec64_new(4294967296, 0), dec64_new(1844674407370955162, 1), "4294967296 * 4294967296");
    test_multiply(nan, nan, nan, "nan * nan");
    test_multiply(nan, zero, zero, "nan * zero");
    test_multiply(nonnan, nonnan, nan, "nonnan * nonnan");
    test_multiply(nonnan, one, nan, "nonnan * 1");
    test_multiply(zero, nan, zero, "0 * nan");
    test_multiply(zero, nonnan, zero, "0 * nonnan");
    test_multiply(zero, zip, zero, "zero * zip");
    test_multiply(zero, maxnum, zero, "zero * maxnum");
    test_multiply(zip, zero, zero, "zip * zero");
    test_multiply(zip, zip, zero, "zip * zip");
    test_multiply(minnum, half, minnum, "minnum * half");
    test_multiply(minnum, minnum, zero, "minnum * minnum");
    test_multiply(epsilon, epsilon, dec64_new(1, -32), "epsilon * epsilon");
    test_multiply(one, nonnan, nan, "1 * nonnan");
    test_multiply(negative_one, one, negative_one, "-1 * 1");
    test_multiply(negative_one, negative_one, one, "-1 * -1");
    test_multiply(two, five, ten, "2 * 5");
    test_multiply(two, maxnum, nan, "2 * maxnum");
    test_multiply(two, dec64_new(36028797018963967, 126), dec64_new(7205759403792793, 127), "2 * a big one");
    test_multiply(three, two, six, "3 * 2");
    test_multiply(ten, dec64_new(36028797018963967, 126), maxnum, "10 * a big one");
    test_multiply(ten, dec64_new(1, 127), dec64_new(10, 127), "10 * 1e127");
    test_multiply(dec64_new(1, 2), dec64_new(1, 127), dec64_new(100, 127), "1e2 * 1e127");
    test_multiply(dec64_new(1, 12), dec64_new(1, 127), dec64_new(1000000000000, 127), "1e2 * 1e127");
    test_multiply(dec64_new(1, 12), dec64_new(1, 127), dec64_new(1000000000000, 127), "1e12 * 1e127");
    test_multiply(dec64_new(3, 16), dec64_new(1, 127), dec64_new(30000000000000000, 127), "3e16 * 1e127");
    test_multiply(dec64_new(3, 17), dec64_new(1, 127), nan, "3e16 * 1e127");
    test_multiply(dec64_new(-3, 16), dec64_new(1, 127), dec64_new(-30000000000000000, 127), "3e16 * 1e127");
    test_multiply(dec64_new(-3, 17), dec64_new(1, 127), nan, "3e16 * 1e127");
    test_multiply(dec64_new(9999999999999999, 0), ten, dec64_new(9999999999999999, 1), "9999999999999999 * 10");
    test_multiply(maxint, zero, zero, "maxint * zero");
    test_multiply(maxint, epsilon, dec64_new(36028797018963967, -16), "maxint * epsilon");
    test_multiply(maxint, maxint, dec64_new(12980742146337068, 17), "maxint * maxint");
    test_multiply(maxint, one_over_maxint, one, "maxint * 1 / maxint");
    test_multiply(negative_maxint, nan, nan, "-maxint * nan");
    test_multiply(negative_maxint, maxint, dec64_new(-12980742146337069, 17), "-maxint * maxint");
    test_multiply(maxnum, maxnum, nan, "maxnum * maxnum");
    test_multiply(maxnum, minnum, maxint, "maxnum * minnum");
    test_multiply(negative_maxint, one, negative_maxint, "-2^55 * 1");
    test_multiply(negative_maxint, negative_one, maxint_plus, "-2^55 * -1");
    test_multiply(dec64_new(-268435456LL, 0), dec64_new(134217728LL, 0), negative_maxint, "-2^28 * 2^27");
    test_multiply(dec64_new(268435456LL, 0), dec64_new(134217728LL, 0), maxint_plus, "2^28 * 2^27");
    test_multiply(dec64_new(189812531LL, 0), dec64_new(189812531LL, 0), dec64_new(36028796924625961LL, 0), "189812531 * 189812531");
    test_multiply(dec64_new(189812532LL, 0), dec64_new(189812532LL, 0), dec64_new(3602879730425102LL, 1), "189812532 * 189812532");
    test_multiply(dec64_new(-189812532LL, 0), dec64_new(189812532LL, 0), dec64_new(-3602879730425102LL, 1), "-189812532 * 189812532");
}

static void test_all_multiply_add() {
    test_multiply_add(zero, nan, three, three, "0 * nan + 3");
    test_multiply_add(nonnan, zip, zip, zero, "nonnan * zip + zip");
    test_multiply_add(zero, zero, nonnan, nan, "0 * 0 + nonnan");
    test_multiply_add(nan, nonnan, one, nan, "nan * nonnan + 1");
    test_multiply_add(nan, one, one, nan, "nan * 1 + 1");
    test_multiply_add(one, nonnan, one, nan, "1 * nonnan + 1");
    test_multiply_add(one, one, nan, nan, "1 * 1 + nan");
    test_multiply_add(two, three, four, ten, "2 * 3 + 4");
    test_multiply_add(two, three, zip, six, "2 * 3 + zip");
    test_multiply_add(two, negative_three, six, zero, "2 * -3 + 6");
    test_multiply_add(half, half, cent, dec64_new(26, -2), "0.5 * 0.5 + 0.01");
    test_multiply_add(half, negative_one, dec64_new(1, 2), dec64_new(995, -1), "0.5 * -1 + 1e2");
    test_multiply_add(maxint, one, one, maxint_plus, "maxint * 1 + 1");
    test_multiply_add(negative_maxint, negative_one, negative_one, maxint, "-maxint * -1 + -1");
/* The product is not rounded. */
    test_multiply_add(maxint, maxint, dec64_new(-12980742146337068, 17), dec64_new(35075030044377089, 0), "maxint * maxint + -12980742146337068e17");
    test_multiply_add(negative_maxint, maxint, dec64_new(12980742146337069, 17), dec64_new(28896172936658944, 0), "-maxint * maxint + 12980742146337069e17");
    test_multiply_add(five, dec64_new(14411518807585587, 0), one, dec64_new(7205759403792794, 1), "5 * 14411518807585587 + 1");
    test_multiply_add(five, dec64_new(14411518807585587, 0), negative_one, dec64_new(7205759403792793, 1), "5 * 14411518807585587 + -1");
/* The exponents are too different to be made equal. */
    test_multiply_add(five, dec64_new(14411518807585587, 0), minnum, dec64_new(7205759403792794, 1), "5 * 14411518807585587 + minnum");
    test_multiply_add(five, dec64_new(14411518807585587, 0), negative_minnum, dec64_new(7205759403792793, 1), "5 * 14411518807585587 + -minnum");
    test_multiply_add(dec64_new(-5, 0), dec64_new(14411518807585587, 0), minnum, dec64_new(-7205759403792793, 1), "-5 * 14411518807585587 + minnum");
    test_multiply_add(maxint, negative_maxint, dec64_new(1, 49), dec64_new(9999999999999999, 33), "maxint * -maxint + 1e49");
    test_multiply_add(maxint, negative_maxint, googol, googol, "maxint * -maxint + googol");
/* The product can be too big or too small to be a dec64. */
    test_multiply_add(two, maxnum, negative_maxnum, dec64_new(36028797018963966, 127), "2 * maxnum + -maxnum");
    test_multiply_add(maxnum, maxnum, negative_maxnum, nan, "maxnum * maxnum + -maxnum");
    test_multiply_add(minnum, minnum, minnum, minnum, "minnum * minnum + minnum");
}

static void test_all_multiply_divide() {
    test_multiply_divide(zero, nan, nan, zero, "0 * nan / nan");
    test_multiply_divide(nonnan, zip, zero, zero, "nonnan * zip / 0");
    test_multiply_divide(zip, one, zero, zero, "zip * 1 / 0");
    test_multiply_divide(nan, nonnan, one, nan, "nan * nonnan / 1");
    test_multiply_divide(nan, one, one, nan, "nan * 1 / 1");
    test_multiply_divide(one, nonnan, one, nan, "1 * nonnan / 1");
    test_multiply_divide(one, one, nonnan, nan, "1 * 1 / nonnan");
    test_multiply_divide(one, one, zip, nan, "1 * 1 / zip");
    test_multiply_divide(six, seven, three, dec64_new(14, 0), "6 * 7 / 3");
    test_multiply_divide(negative_two, three, four, dec64_new(-15, -1), "-2 * 3 / 4");
    test_multiply_divide(two, negative_three, negative_four, dec64_new(15, -1), "2 * -3 / -4");
    test_multiply_divide(one, one, maxint, one_over_maxint, "1 * 1 / maxint");
    test_multiply_divide(maxint, maxint, one, dec64_new(12980742146337068, 17), "maxint * maxint / 1");
    test_multiply_divide(negative_maxint, negative_maxint, negative_maxint, negative_maxint, "-maxint * -maxint / -maxint");
/* The product is not rounded. */
    test_multiply_divide(maxint, maxint, maxint, maxint, "maxint * maxint / maxint");
    test_multiply_divide(dec64_new(6004799503160661, 0), seven, three, dec64_new(14011198840708209, 0), "6004799503160661 * 7 / 3");
    test_multiply_divide(dec64_new(-6004799503160661, 0), dec64_new(15, 0), three, dec64_new(-30023997515803305, 0), "-6004799503160661 * 15 / 3");
/* The product can be too big or too small to be a dec64. */
    test_multiply_divide(maxnum, maxnum, maxnum, maxnum, "maxnum * maxnum / maxnum");
    test_multiply_divide(minnum, minnum, minnum, minnum, "minnum * minnum / minnum");
    test_multiply_divide(maxnum, ten, one, nan, "maxnum * 10 / 1");
    test_multiply_divide(minnum, one, ten, zero, "minnum * 1 / 10");
}

static void test_all_neg() {
    test_neg(nan, nan, "nan");
    test_neg(nonnan, nan, "nonnan");
    test_neg(100, zero, "zero alias");
    test_neg(zero, zero, "zero");
    test_neg(zip, zero, "zip");
    test_neg(one, negative_one, "one");
    test_neg(negative_one, one, "-1");
    test_neg(maxint, dec64_new(-36028797018963967, 0), "maxint");
    test_neg(negative_maxint, maxint_plus, "-maxint");
    test_neg(maxnum, dec64_new(-36028797018963967, 127), "maxnum");
    test_neg(negative_maxnum, nan, "-maxnum");
}

static void test_all_new() {
    test_new(922337203685477581, 1, 0x20C49BA5E353F803, "922337203685477581e1");
    test_new(0, 0, zero, "zero");
    test_new(0, 1000, zero, "0e1000");
    test_new(0, -1000, zero, "0e-1000");
    test_new(1, 0, (1 << 8), "one");
    test_new(1, 1000, nan, "0e1000");
    test_new(1, -1000, zero, "0e-1000");
    test_new(1, -100000, zero, "1e-100000");
    test_new(-1, 127, 0xFFFFFFFFFFFFFF7F, "-1e127");
    test_new(-1, 128, (-10 << 8) + 127, "-1e128");
    test_new(1, -128, zero, "1e-128");
    test_new(-1, 143, (-10000000000000000LL << 8) + 127, "-1e143");
    test_new(-1, 144, nan, "-1e144");
    test_new(10, -128, minnum, "10e-128");
    test_new(100, -129, minnum, "100e-129");
    test_new(10000000000000001, -16, (10000000000000001 << 8) + (0xff & -16), "10000000000000001, -16");
    test_new(36028797018963967, 0, (36028797018963967 << 8), "3602879701896397e0");
    test_new(-36028797018963967, 0, -36028797018963967 << 8, "-3602879701896397e0");
    test_new(36028797018963967, -128, (3602879701896397 << 8) + (0xff & -127), "36028797018963967e-128");
    test_new(36028797018963967, -129, (360287970189640 << 8) + (0xff & -127), "36028797018963967e-129");
    test_new(36028797018963967, -130, (36028797018964 << 8) + (0xff & -127), "36028797018963967e-130");
    test_new(36028797018963967, -131, (3602879701896 << 8) + (0xff & -127), "36028797018963967e-131");
    test_new(36028797018963967, -132, (360287970190 << 8) + (0xff & -127), "36028797018963967e-132");
    test_new(36028797018963967, -133, (36028797019 << 8) + (0xff & -127), "36028797018963967e-133");
    test_new(36028797018963967, -134, (3602879702LL << 8) + (0xff & -127), "36028797018963967e-134");
    test_new(36028797018963967, -135, (360287970LL << 8) + (0xff & -127), "36028797018963967e-135");
    test_new(36028797018963967, -136, (36028797LL << 8) + (0xff & -127), "36028797018963967e-136");
    test_new(36028797018963967, -137, (3602880LL << 8) + (0xff & -127), "36028797018963967e-137");
    test_new(36028797018963967, -138, (360288LL << 8) + (0xff & -127), "36028797018963967e-138");
    test_new(36028797018963967, -139, (36029LL << 8) + (0xff & -127), "36028797018963967e-139");
    test_new(36028797018963967, -140, (3603LL << 8) + (0xff & -127), "36028797018963967e-140");
    test_new(36028797018963967, -141, (360LL << 8) + (0xff & -127), "36028797018963967e-141");
    test_new(36028797018963967, -142, (36LL << 8) + (0xff & -127), "36028797018963967e-142");
    test_new(36028797018963967, -143, (4LL << 8) + (0xff & -127), "36028797018963967e-143");
    test_new(36028797018963967, -144, zero, "36028797018963967e-144");
    test_new(360287970189639670, 0, (36028797018963967 << 8) + 1, "36028797018963970e0");
    test_new(-360287970189639670, 0, (-36028797018963967 << 8) + 1, "-36028797018963970e0");
    test_new(3602879701896396700, 0, (36028797018963967 << 8) + 2, "3602879701896396700e0");
    test_new(-3602879701896396700, 0, (-36028797018963967 << 8) + 2, "-3602879701896396700e0");
    test_new(3602879701896396701, 0, (36028797018963967 << 8) + 2, "3602879701896396701e0");
    test_new(-3602879701896396701, 0, (-36028797018963967 << 8) + 2, "-3602879701896396701e0");
    test_new(360287970189639674, 0, (36028797018963967 << 8) + 1, "36028797018963974e0");
    test_new(-360287970189639674, 0, (-36028797018963967 << 8) + 1, "-36028797018963974e0");
    test_new(3602879701896396740, 0, (36028797018963967 << 8) + 2, "3602879701896396740e0");
    test_new(-3602879701896396740, 0, (-36028797018963967 << 8) + 2, "-3602879701896396740e0");
    test_new(3602879701896396749, 0, (36028797018963967 << 8) + 2, "3602879701896396749e0");
    test_new(-3602879701896396749, 0, (-36028797018963967 << 8) + 2, "-3602879701896396749e0");
    test_new(-360287970189639675, 0, (-36028797018963968 << 8) + 1, "-36028797018963975e0");
    test_new(360287970189639675, 0, (3602879701896397 << 8) + 2, "36028797018963975e0");
    test_new(-3602879701896396750, 0, (-36028797018963968 << 8) + 2, "-3602879701896396750e0");
    test_new(3602879701896396750, 0, (3602879701896397 << 8) + 3, "3602879701896396750e0");
    test_new(-36028797018963968, 0, (-36028797018963968 << 8), "-3602879701896398e0");
    test_new(-36028797018963968, -147, zero, "-36028797018963968e-147");
    test_new(-3602879701896396800, 0, (-36028797018963968 << 8) + 2, "-3602879701896396800e0");
    test_new(3602879701896396800, 0, (3602879701896397 << 8) + 3, "3602879701896396800e0");
    test_new(4611686018427387903, 0, (4611686018427388 << 8) + 3, "4611686018427387903");
    test_new(-4611686018427387903, 0, (-4611686018427388 << 8) + 3, "-4611686018427387903");
    test_new(9223372036854775499, 0, (9223372036854775 << 8) + 3, "9223372036854775499");
    test_new(-9223372036854775499, 0, (-9223372036854775 << 8) + 3, "-9223372036854775499");
    test_new(3689348814741910499, 0, (3689348814741910 << 8) + 3, "3689348814741910499");
    test_new(-3689348814741910499, 0, (-3689348814741910 << 8) + 3, "-3689348814741910499");
    test_new(-368934881474191049, 0, (-368934881474191 << 8) + 3, "-368934881474191049");
    test_new(-36893488147419104, 0, (-3689348814741910 << 8) + 1, "-36893488147419104");
    test_new(49, -129, zero, "49e-129");
    test_new(50, -129, minnum, "50e-129");
    test_new(-444444444444444444, 0, (-4444444444444444 << 8) + 2, "-444444444444444444");
    test_new(-4444444444444444444, 0, (-4444444444444444 << 8) + 3, "-4444444444444444444");
    test_new(500000000000, -139, minnum, "500000000000e-139");
    test_new(-500000000000, -139, negative_minnum, "-500000000000e-139");
    test_new(5000000000000000000, -145, (5 << 8) + (0x81), "5000000000000000000e-145");
    test_new(-5000000000000000000, -146, negative_minnum, "-5000000000000000000e-146");
    test_new(-5555555555555555, 0, (-5555555555555555 << 8) + 0, "-55555555555555555");
    test_new(-55555555555555555, 0, (-5555555555555556 << 8) + 1, "-55555555555555555");
    test_new(-555555555555555555, 0, (-5555555555555556 << 8) + 2, "-555555555555555555");
    test_new(-5555555555555555555, 0, (-5555555555555556 << 8) + 3, "-5555555555555555555");
    test_new(-5555555555555554, 0, (-5555555555555554 << 8) + 0, "-55555555555555555");
    test_new(-55555555555555554, 0, (-5555555555555555 << 8) + 1, "-55555555555555555");
    test_new(576460752303423487, 0, (5764607523034235 << 8) + 2, "1152921504606846975");
    test_new(-576460752303423487, 0, (-5764607523034235 << 8) + 2, "-1152921504606846975");
    test_new(72057594037927935, 0, (7205759403792794 << 8) + 1, "72057594037927935");
    test_new(-72057594037927935, 0, (-7205759403792794 << 8) + 1, "-72057594037927935");
    test_new(9223372036854775807, 0, (9223372036854776 << 8) + 3, "9223372036854775807");
    test_new(-9223372036854775807, 0, (-9223372036854776 << 8) + 3, "-9223372036854775807");
    test_new(-9223372036854775807, 124, (-9223372036854776 << 8) + 127, "-9223372036854775807e124");
    test_new(-9223372036854775807, 125, nan, "-9223372036854775807e125");
    test_new(-9223372036854775807, -132, (-92233720368548 << 8) + (0x81), "-9223372036854775807e-132");
    test_new(-9223372036854775807, -133, (-9223372036855 << 8) + (0x81), "-9223372036854775807e-133");
    test_new(9223372036854775807, -143, (922LL << 8) + (0xff & -127), "9223372036854775807e-143");
    test_new(9223372036854775807, -144, (92LL << 8) + (0xff & -127), "9223372036854775807e-144");
    test_new(-9223372036854775807, -145, (-9 << 8) + (0x81), "-9223372036854775807e-145");
    test_new(9223372036854775807, -145, (9LL << 8) + (0xff & -127), "9223372036854775807e-145");
    test_new(-9223372036854775807, -146, 0xFFFFFFFFFFFFFF00 + (0x81), "-9223372036854775807e-146");
    test_new(9223372036854775807, -146, (1LL << 8) + (0xff & -127), "9223372036854775807e-146");
    test_new(-360287970189639683, 0, dec64_new(-36028797018963968, 1), "-360287970189639683");
    test_new(-360287970189639684, 0, dec64_new(-36028797018963968, 1), "-360287970189639684");
}

void test_all_normal() {
    test_normal(nan, nan, "nan");
    test_normal(nonnan, nan, "nonnan");
    test_normal(zero, zero, "zero");
    test_normal(zip, zero, "zip");
    test_normal(epsilon, epsilon, "epsilon");
    test_normal(ten, ten, "ten");
    test_normal(dec64_new(-10000000000000000, -16), negative_one, "-1");
    test_normal(one, one, "one");
    test_normal(dec64_new(1, 1), dec64_new(10, 0), "10");
    test_normal(dec64_new(1, 2), dec64_new(100, 0), "100");
    test_normal(dec64_new(1, 3), dec64_new(1000, 0), "1000");
    test_normal(dec64_new(1, 4), dec64_new(10000, 0), "10000");
    test_normal(dec64_new(1, 5), dec64_new(100000, 0), "100000");
    test_normal(dec64_new(1, 6), dec64_new(1000000, 0), "1000000");
    test_normal(dec64_new(1, 7), dec64_new(10000000, 0), "10000000");
    test_normal(dec64_new(1, 8), dec64_new(100000000, 0), "100000000");
    test_normal(dec64_new(1, 9), dec64_new(1000000000, 0), "1000000000");
    test_normal(dec64_new(1, 10), dec64_new(10000000000, 0), "100000000000");
    test_normal(dec64_new(1, 11), dec64_new(100000000000, 0), "1000000000000");
    test_normal(dec64_new(1, 12), dec64_new(1000000000000, 0), "10000000000000");
    test_normal(dec64_new(1, 13), dec64_new(10000000000000, 0), "100000000000000");
    test_normal(dec64_new(1, 14), dec64_new(100000000000000, 0), "1000000000000000");
    test_normal(dec64_new(1, 15), dec64_new(1000000000000000, 0), "10000000000000000");
    test_normal(dec64_new(1, 16), dec64_new(10000000000000000, 0), "100000000000000000");
    test_normal(dec64_new(1, 17), dec64_new(100000000000000000, 0), "1000000000000000000");
    test_normal(cent, cent, "cent");
    test_normal(pi, pi, "pi");
    test_normal(dec64_new(10, -1), one, "one alias 1");
    test_normal(dec64_new(100, -2), one, "one alias 2");
    test_normal(dec64_new(1000, -3), one, "one alias 3");
    test_normal(dec64_new(10000, -4), one, "one alias 4");
    test_normal(dec64_new(100000, -5), one, "one alias 5");
    test_normal(dec64_new(1000000, -6), one, "one alias 6");
    test_normal(dec64_new(10000000, -7), one, "one alias 7");
    test_normal(dec64_new(100000000, -8), one, "one alias 8");
    test_normal(dec64_new(1000000000, -9), one, "one alias 9");
    test_normal(dec64_new(10000000000, -10), one, "one alias 10");
    test_normal(dec64_new(100000000000, -11), one, "one alias 11");
    test_normal(dec64_new(1000000000000, -12), one, "one alias 12");
    test_normal(dec64_new(10000000000000, -13), one, "one alias 13");
    test_normal(dec64_new(100000000000000, -14), one, "one alias 14");
    test_normal(dec64_new(1000000000000000, -15), one, "one alias 15");
    test_normal(dec64_new(10000000000000000, -16), one, "one alias 16");
    test_normal(dec64_new(-12500000000000000, -16), dec64_new(-125, -2), "-1.25");
    test_normal(dec64_new(-1, 3), dec64_new(-1000, 0), "-1000");
    test_normal(dec64_new(-1, 16), dec64_new(-10000000000000000, 0), "-10000000000000000");
    test_normal(dec64_new(-1, 17), dec64_new(-10000000000000000, 1), "-100000000000000000");
    test_normal(dec64_new(-36028797018963968, 1), dec64_new(-36028797018963968, 1), "-minint 1");
}

static void test_all_round() {
    test_round(nan, nan, nan, "nan");
    test_round(nonnan, nonnan, nan, "nonnan nonnan");
    test_round(nonnan, 0, nan, "nonnan 0");
    test_round(0, nonnan, zero, "0 nonnan");
    test_round(pi, nonnan, three, "pi");
    test_round(pi, pi, nan, "pi");
    test_round(pi, dec64_new(0, 100), three, "pi");
    test_round(zero, zip, zero, "zero zip");
    test_round(zip, zero, zero, "zip zero");
    test_round(zip, zip, zero, "zip zip");
    test_round(pi, dec64_new(-18, 0), pi, "pi -18");
    test_round(pi, dec64_new(-17, 0), pi, "pi -17");
    test_round(pi, dec64_new(-16, 0), dec64_new(31415926535897932, -16), "pi -16");
    test_round(pi, dec64_new(-15, 0), dec64_new(3141592653589793, -15), "pi -15");
    test_round(pi, dec64_new(-14, 0), dec64_new(314159265358979, -14), "pi -14");
    test_round(pi, dec64_new(-13, 0), dec64_new(31415926535898, -13), "pi -13");
    test_round(pi, dec64_new(-12, 0), dec64_new(314159265359, -11), "pi -12");
    test_round(pi, dec64_new(-11, 0), dec64_new(314159265359, -11), "pi -11");
    test_round(pi, dec64_new(-10, 0), dec64_new(31415926536, -10), "pi -10");
    test_round(pi, dec64_new(-9, 0), dec64_new(3141592654, -9), "pi -9");
    test_round(pi, dec64_new(-8, 0), dec64_new(314159265, -8), "pi -8");
    test_round(pi, dec64_new(-7, 0), dec64_new(31415927, -7), "pi -7");
    test_round(pi, dec64_new(-6, 0), dec64_new(3141593, -6), "pi -6");
    test_round(pi, dec64_new(-5, 0), dec64_new(314159, -5), "pi -5");
    test_round(pi, dec64_new(-4, 0), dec64_new(31416, -4), "pi -4");
    test_round(pi, dec64_new(-3, 0), dec64_new(3142, -3), "pi -3");
    test_round(pi, dec64_new(-2, 0), dec64_new(314, -2), "pi -2");
    test_round(pi, negative_one, dec64_new(31, -1), "pi -1");
    test_round(pi, zero, three, "pi 0");
    test_round(negative_pi, dec64_new(-18, 0), negative_pi, "-pi -18");
    test_round(negative_pi, dec64_new(-17, 0), negative_pi, "-pi -17");
    test_round(negative_pi, dec64_new(-16, 0), dec64_new(-31415926535897932, -16), "-pi -16");
    test_round(negative_pi, dec64_new(-15, 0), dec64_new(-3141592653589793, -15), "-pi -15");
    test_round(negative_pi, dec64_new(-14, 0), dec64_new(-314159265358979, -14), "-pi -14");
    test_round(negative_pi, dec64_new(-13, 0), dec64_new(-31415926535898, -13), "-pi -13");
    test_round(negative_pi, dec64_new(-12, 0), dec64_new(-314159265359, -11), "-pi -12");
    test_round(negative_pi, dec64_new(-11, 0), dec64_new(-314159265359, -11), "-pi -11");
    test_round(negative_pi, dec64_new(-10, 0), dec64_new(-31415926536, -10), "-pi -10");
    test_round(negative_pi, dec64_new(-9, 0), dec64_new(-3141592654LL, -9), "-pi -9");
    test_round(negative_pi, dec64_new(-8, 0), dec64_new(-314159265, -8), "-pi -8");
    test_round(negative_pi, dec64_new(-7, 0), dec64_new(-31415927, -7), "-pi -7");
    test_round(negative_pi, dec64_new(-6, 0), dec64_new(-3141593, -6), "-pi -6");
    test_round(negative_pi, dec64_new(-5, 0), dec64_new(-314159, -5), "-pi -5");
    test_round(negative_pi, dec64_new(-4, 0), dec64_new(-31416, -4), "-pi -4");
    test_round(negative_pi, dec64_new(-3, 0), dec64_new(-3142, -3), "-pi -3");
    test_round(negative_pi, dec64_new(-2, 0), dec64_new(-314, -2), "-pi -2");
    test_round(negative_pi, negative_one, dec64_new(-31, -1), "-pi -1");
    test_round(negative_pi, zero, dec64_new(-3, 0), "-pi 0");
    test_round(dec64_new(449, -2), dec64_new(-2, 0), dec64_new(449, -2), "4.49 -2");
    test_round(dec64_new(449, -2), negative_one, dec64_new(45, -1), "4.49 -1");
    test_round(dec64_new(449, -2), zero, four, "4.49 0");
    test_round(dec64_new(450, -2), zero, five, "4.50 0");
    test_round(dec64_new(-449, -2), dec64_new(-2, 0), dec64_new(-449, -2), "-4.49 -2");
    test_round(dec64_new(-449, -2), negative_one, dec64_new(-45, -1), "-4.49 -1");
    test_round(dec64_new(-449, -2), zero, dec64_new(-4, 0), "-4.49 0");
    test_round(dec64_new(-450, -2), zero, dec64_new(-5, 0), "-4.50 0");
    test_round(half, zero, one, "0.5 0");
    test_round(dec64_new(-5, -1), zero, negative_one, "-0.5 0");
    test_round(dec64_new(-5, -3), dec64_new(-2, 0), dec64_new(-1, -2), "-0.005 -2");
    test_round(maxint, negative_one, maxint, "maxint -1");
    test_round(maxint, zero, maxint, "maxint 0");
    test_round(maxint, one, dec64_new(3602879701896397, 1), "maxint 1");
    test_round(maxint, two, dec64_new(3602879701896400, 1), "maxint 2");
    test_round(maxint, dec64_new(200, -2), dec64_new(3602879701896400, 1), "maxint 2");
    test_round(maxint, three, dec64_new(3602879701896400, 1), "maxint 3");
    test_round(maxint, four, dec64_new(36028797018960000, 0), "maxint 4");
    test_round(maxint, five, dec64_new(36028797019000000, 0), "maxint 5");
    test_round(maxint, six, dec64_new(36028797019000000, 0), "maxint 6");
    test_round(maxint, seven, dec64_new(36028797020000000, 0), "maxint 7");
    test_round(maxint, eight, dec64_new(36028797000000000, 0), "maxint 8");
    test_round(maxint, nine, dec64_new(36028797000000000, 0), "maxint 9");
    test_round(maxint, ten, dec64_new(36028800000000000, 0), "maxint 10");
    test_round(maxint, dec64_new(11, 0), dec64_new(36028800000000000, 0), "maxint 11");
    test_round(maxint, dec64_new(12, 0), dec64_new(36029000000000000, 0), "maxint 12");
    test_round(maxint, dec64_new(13, 0), dec64_new(36030000000000000, 0), "maxint 13");
    test_round(maxint, dec64_new(14, 0), dec64_new(36000000000000000, 0), "maxint 14");
    test_round(maxint, dec64_new(15, 0), dec64_new(36000000000000000, 0), "maxint 15");
    test_round(maxint, dec64_new(16, 0), dec64_new(40000000000000000, 0), "maxint 16");
    test_round(maxint, dec64_new(17, 0), zero, "maxint 17");
    test_round(dec64_new(34999999999999999, 0), zero, dec64_new(34999999999999999, 0), "34999999999999999 0");
    test_round(dec64_new(34999999999999995, 0), one, dec64_new(35000000000000000, 0), "34999999999999995 1");
    test_round(dec64_new(34999999999999994, 0), one, dec64_new(34999999999999990, 0), "34999999999999994 1");
    test_round(dec64_new(34999999999999950, 0), two, dec64_new(35000000000000000, 0), "34999999999999950 2");
    test_round(dec64_new(34999999999999949, 0), two, dec64_new(34999999999999900, 0), "34999999999999949 2");
    test_round(dec64_new(34999999999999500, 0), three, dec64_new(35000000000000000, 0), "34999999999999500 3");
    test_round(dec64_new(34999999999999499, 0), three, dec64_new(34999999999999000, 0), "34999999999999499 3");
    test_round(dec64_new(34999999999995000, 0), four, dec64_new(35000000000000000, 0), "34999999999995000 4");
    test_round(dec64_new(34999999999994999, 0), four, dec64_new(34999999999990000, 0), "34999999999994999 4");
    test_round(dec64_new(34999999999950000, 0), five, dec64_new(35000000000000000, 0), "34999999999950000 5");
    test_round(dec64_new(34999999999949999, 0), five, dec64_new(34999999999900000, 0), "34999999999949999 5");
    test_round(dec64_new(34999999999500000, 0), six, dec64_new(35000000000000000, 0), "34999999999500000 6");
    test_round(dec64_new(34999999999499999, 0), six, dec64_new(34999999999000000, 0), "34999999999499999 6");
    test_round(dec64_new(34999999995000000, 0), seven, dec64_new(35000000000000000, 0), "34999999995000000 7");
    test_round(dec64_new(34999999994999999, 0), seven, dec64_new(34999999990000000, 0), "34999999994999999 7");
    test_round(dec64_new(34999999950000000, 0), eight, dec64_new(35000000000000000, 0), "34999999950000000 8");
    test_round(dec64_new(34999999949999999, 0), eight, dec64_new(34999999900000000, 0), "34999999949999999 8");
    test_round(dec64_new(34999999500000000, 0), nine, dec64_new(35000000000000000, 0), "34999999950000000 9");
    test_round(dec64_new(34999999499999999, 0), nine, dec64_new(34999999000000000, 0), "34999999949999999 9");
    test_round(dec64_new(34999995000000000, 0), ten, dec64_new(35000000000000000, 0), "34999999950000000 10");
    test_round(dec64_new(34999994999999999, 0), ten, dec64_new(34999990000000000, 0), "34999999949999999 10");
    test_round(dec64_new(34999950000000000, 0), dec64_new(11, 0), dec64_new(35000000000000000, 0), "34999950000000000 11");
    test_round(dec64_new(34999949999999999, 0), dec64_new(11, 0), dec64_new(34999900000000000, 0), "34999949999999999 11");
    test_round(dec64_new(34999500000000000, 0), dec64_new(12, 0), dec64_new(35000000000000000, 0), "34999500000000000 12");
    test_round(dec64_new(34999499999999999, 0), dec64_new(12, 0), dec64_new(34999000000000000, 0), "34999499999999999 12");
    test_round(dec64_new(34995000000000000, 0), dec64_new(13, 0), dec64_new(35000000000000000, 0), "34995000000000000 13");
    test_round(dec64_new(34994999999999999, 0), dec64_new(13, 0), dec64_new(34990000000000000, 0), "34994999999999999 13");
    test_round(dec64_new(34950000000000000, 0), dec64_new(14, 0), dec64_new(35000000000000000, 0), "34950000000000000 14");
    test_round(dec64_new(34949999999999999, 0), dec64_new(14, 0), dec64_new(34900000000000000, 0), "34949999999999999 14");
    test_round(dec64_new(34500000000000000, 0), dec64_new(15, 0), dec64_new(35000000000000000, 0), "34500000000000000 15");
    test_round(dec64_new(34499999999999999, 0), dec64_new(15, 0), dec64_new(34000000000000000, 0), "34499999999999999 15");
    test_round(dec64_new(34999999999999999, 0), dec64_new(16, 0), dec64_new(30000000000000000, 0), "34999999999999999 16");
    test_round(dec64_new(34999999999999999, 0), dec64_new(17, 0), zero, "34999999999999999 17");
    test_round(dec64_new(-34999999999999999, 0), dec64_new(17, 0), zero, "-34999999999999999 17");
    test_round(dec64_new(-34999950000000000, 0), dec64_new(11, 0), dec64_new(-35000000000000000, 0), "-34999950000000000 11");
    test_round(dec64_new(-34999949999999999, 0), dec64_new(11, 0), dec64_new(-34999900000000000, 0), "-34999949999999999 11");
    test_round(dec64_new(-34999500000000000, 0), dec64_new(12, 0), dec64_new(-35000000000000000, 0), "-34999500000000000 12");
    test_round(dec64_new(-34999499999999999, 0), dec64_new(12, 0), dec64_new(-34999000000000000, 0), "-34999499999999999 12");
    test_round(dec64_new(-34995000000000000, 0), dec64_new(13, 0), dec64_new(-35000000000000000, 0), "-34995000000000000 13");
    test_round(dec64_new(-34994999999999999, 0), dec64_new(13, 0), dec64_new(-34990000000000000, 0), "-34994999999999999 13");
    test_round(dec64_new(-34950000000000000, 0), dec64_new(14, 0), dec64_new(-35000000000000000, 0), "-34950000000000000 14");
    test_round(dec64_new(-34949999999999999, 0), dec64_new(14, 0), dec64_new(-34900000000000000, 0), "-34949999999999999 14");
    test_round(dec64_new(-34500000000000000, 0), dec64_new(15, 0), dec64_new(-35000000000000000, 0), "-34500000000000000 15");
    test_round(dec64_new(-34499999999999999, 0), dec64_new(15, 0), dec64_new(-34000000000000000, 0), "-34499999999999999 15");
    test_round(dec64_new(-34999999999999999, 0), dec64_new(16, 0), dec64_new(-30000000000000000, 0), "-34999999999999999 16");
    test_round(dec64_new(-34999999999999999, 0), dec64_new(17, 0), zero, "-34999999999999999 17");
}

static void test_all_signum() {
    test_signum(nan, nan, "nan");
    test_signum(nonnan, nan, "nonnan");
    test_signum(zero, zero, "zero");
    test_signum(zip, zero, "zip");
    test_signum(dec64_new(0, -16), zero, "zero");
    test_signum(minnum, one, "minnum");
    test_signum(epsilon, one, "epsilon");
    test_signum(cent, one, "cent");
    test_signum(half, one, "half");
    test_signum(one, one, "one");
    test_signum(negative_one, negative_one, "negative_one");
    test_signum(dec64_new(-12500000000000000, -16), negative_one, "-1.25");
    test_signum(dec64_new(-1500000000000000, -15), negative_one, "-1.5");
    test_signum(dec64_new(-1560000000000000, -15), negative_one, "-1.56");
    test_signum(dec64_new(20000000000000000, -16), one, "two");
    test_signum(e, one, "e");
    test_signum(pi, one, "pi");
    test_signum(negative_maxint, negative_one, "negative_maxint");
    test_signum(maxint, one, "maxint");
    test_signum(maxnum, one, "maxnum");
}

static void test_all_subtract() {
    test_subtract(nan, three, nan, "nan - 3");
    test_subtract(nonnan, nonnan, nan, "nonnan - nonnan");
    test_subtract(nonnan, one, nan, "nonnan - 1");
    test_subtract(zero, nonnan, nan, "0 - nonnan");
    test_subtract(zero, zip, zero, "zero - zip");
    test_subtract(zero, negative_pi, pi, "0 - -pi");
    test_subtract(zero, pi, negative_pi, "0 - pi");
    test_subtract(zero, negative_maxint, maxint_plus, "-maxint");
    test_subtract(zero, negative_maxnum, nan, "0 - -maxnum");
    test_subtract(zip, zero, zero, "zip - zero");
    test_subtract(zip, zip, zero, "zip - zip");
    test_subtract(epsilon, epsilon, zero, "epsilon - epsilon");
    test_subtract(one, negative_maxint, maxint_plus, "1  - -maxint");
    test_subtract(one, epsilon, almost_one, "1 - epsilon");
    test_subtract(one, almost_one, epsilon, "1 - almost_one");
    test_subtract(negative_one, negative_maxint, maxint, "-1  - -maxint");
    test_subtract(three, nan, nan, "3 - nan");
    test_subtract(three, dec64_new(30000000000000000, -16), zero, "equal but with different exponents");
    test_subtract(three, four, dec64_new(-1, 0), "3 - 4");
    test_subtract(negative_pi, negative_pi, zero, "-pi - 0");
    test_subtract(negative_pi, zero, negative_pi, "-pi - 0");
    test_subtract(four, dec64_new(4000000000000000, -15), zero, "equal but with different exponents");
    test_subtract(ten, six, four, "10 - 6");
    test_subtract(maxint, negative_maxint, dec64_new(7205759403792794, 1), "-maxint");
    test_subtract(maxint, maxint_plus, dec64_new(-3, 0), "maxint - (maxint + 1)");
    test_subtract(negative_maxint, negative_maxint, zero, "-maxint - -maxint");
    test_subtract(maxnum, maxint, maxnum, "maxnum - maxint");
    test_subtract(maxnum, negative_maxint, maxnum, "maxnum - -maxint");
    test_subtract(zero, negative_maxint, dec64_new(36028797018963968, 0), "0 - -maxint");
    test_subtract(one, negative_maxint, dec64_new(36028797018963969, 0), "1 - -maxint");
    test_subtract(ten, negative_maxint, dec64_new(36028797018963978, 0), "10 - -maxint");
    test_subtract(dec64_new(5, -20), negative_maxint, dec64_new(36028797018963968, 0), "5e-20 - -maxint");
    test_subtract(dec64_new(5, 3), negative_maxint, dec64_new(36028797018968968, 0), "5e3 - -maxint");
    test_subtract(dec64_new(92, 17), negative_maxint, dec64_new(9236028797018964, 3), "92e17 - -maxint");
    test_subtract(maxnum, maxnum, zero, "maxnum - maxnum");
    test_subtract(almost_negative_one, almost_negative_one, zero, "almost_negative_one - almost_negative_one");
}

static int do_tests(int level_of_detail) {
/*
    Level of detail:
        3 full
        2 errors only
        1 error summary
        0 none
*/
    level = level_of_detail;
    nr_fail = 0;
    nr_pass = 0;

    test_all_abs();
    test_all_add();
    test_all_ceiling();
    test_all_dec();
    test_all_divide();
    test_all_divide_wide();
    test_all_floor();
    test_all_inc();
    test_all_integer_divide();
    test_all_is_equal();
    test_all_is_false();
    test_all_is_integer();
    test_all_is_less();
    test_all_is_nan();
    test_all_is_zero();
    test_all_modulo();
    test_all_multiply();
    test_all_multiply_wide();
    test_all_multiply_add();
    test_all_multiply_divide();
    test_all_neg();
    test_all_new();
    test_all_normal();
    test_all_round();
    test_all_signum();
    test_all_subtract();

    printf("\n\n%i pass, %i fail.\n", nr_pass, nr_fail);
    return nr_fail;
}

int main(int argc, char* argv[]) {
    define_constants();
    return do_tests(2);
}
