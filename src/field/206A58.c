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

/* reads a decimal number */
s8 *func_00206AE0(s8 *text, s32 *value) {
    s32 number = 0;
    s32 zero = '0';

    while ((*(s32 (**)(s32)) 0x1019BC)(*text) != 0) {
        number = number * 10;
        number = (number - zero) + (*(text++));
    }
    *value = number;
    return text;
}
