#include "common.h"

/* skips blanks, an '=' and the blanks after it */
s8 *func_00206A58(s8 *text) {
    while (*text == ' ' || *text == '\t') {
        text++;
    }
    if (*text == '=') {
        text++;
    }
    while (*text == ' ' || *text == '\t') {
        text++;
    }
    return text;
}
