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

/* reads a hexadecimal number */
char *func_00206B60(char *p, s32 *out) {
    s32 value = 0;

    while ((*(s32 (**)(s32))0x1019C4)(*p) != 0) {
        if ((*(s32 (**)(s32))0x1019BC)(*p) != 0) {
            value <<= 4;
            value += *p++ - '0';
        } else {
            value <<= 4;
            value += (*(s32 (**)(s32))0x1019A4)(*p++) - 0x37;
        }
    }
    *out = value;
    return p;
}
