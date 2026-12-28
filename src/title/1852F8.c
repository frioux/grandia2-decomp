#include "common.h"

/* skips blanks, an '=' and the blanks after it */
s8 *func_001852F8(s8 *text) {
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

/* reads a decimal number */

/* reads a hexadecimal number */
