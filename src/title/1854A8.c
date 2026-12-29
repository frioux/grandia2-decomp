#include "common.h"
#include "slots.h"

/* skips to the first byte of a word, and returns where it ends */
s8 *func_001854A8(s8 *text, s8 **start) {
    while (func_0029A2F8(*text) == 0) {
        text++;
    }
    *start = text;
    while (isxdigit(*text) != 0) {
        text++;
    }
    return text;
}
