#include "common.h"

/* skips blanks, an '=' and the blanks after it */

/* reads a decimal number */
s8 *func_00185380(s8 *text, s32 *value) {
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
