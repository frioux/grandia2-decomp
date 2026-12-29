#include "common.h"

/* Splits a number into its eight decimal digits and returns how many of the
 * leading ones are zero. */
s32 UtilSplitDigits(s32 value, s32 *digits) {
    s32 rest = value;

    digits[0] = digits[1] = digits[2] = digits[3] = digits[4] = digits[5] = digits[6] = digits[7] = 0;
    while (rest > 9999999) {
        rest -= 10000000;
        (*digits)++;
    }
    digits++;
    while (rest > 999999) {
        rest -= 1000000;
        (*digits)++;
    }
    digits++;
    while (rest > 99999) {
        rest -= 100000;
        (*digits)++;
    }
    digits++;
    while (rest >= 10000) {
        rest -= 10000;
        (*digits)++;
    }
    digits++;
    while (rest >= 1000) {
        rest -= 1000;
        (*digits)++;
    }
    digits++;
    while (rest >= 100) {
        rest -= 100;
        (*digits)++;
    }
    digits++;
    while (rest >= 10) {
        rest -= 10;
        (*digits)++;
    }
    digits++;
    *digits = rest;
    if (value > 9999999) {
        return 0;
    }
    if (value > 999999) {
        return 1;
    }
    if (value > 99999) {
        return 2;
    }
    if (value >= 10000) {
        return 3;
    }
    if (value >= 1000) {
        return 4;
    }
    if (value >= 100) {
        return 5;
    }
    return value >= 10 ? 6 : 7;
}
