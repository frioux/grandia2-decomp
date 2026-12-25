#include "common.h"

/* Copies the next word of the battle configuration text and skips the rest of
 * its line. */
void func_00109988(char **cursor, char *out) {
    while (**cursor == ' ' || **cursor == '\t') {
        (*cursor)++;
    }
    while (**cursor != ' ' && **cursor != '\t' && **cursor != '\n') {
        *out++ = **cursor;
        ++*cursor;
    }
    *out = 0;
    while (**cursor != '\n') {
        (*cursor)++;
    }
    (*cursor)++;
}
