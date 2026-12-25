#include "common.h"

/* Reads a decimal number from the battle configuration text, and with
 * `skip` 1 the rest of its line. */
s32 func_00109890(char **cursor, s32 skip) {
    s32 value = 0;

    while (**cursor == ' ' || **cursor == '\t') {
        (*cursor)++;
    }
    while ((u8)(**cursor - '0') < 10) {
        value = value * 10 - '0' + **cursor;
        (*cursor)++;
    }
    if (skip == 1) {
        while (**cursor != '\n') {
            ++*cursor;
        }
        ++*cursor;
    }
    return value;
}
