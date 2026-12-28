#include "common.h"
#include "slots.h"

/* skips blanks, an '=' and the blanks after it */

/* reads a decimal number */
s8 *func_00185380(s8 *text, s32 *value) {
    s32 number = 0;
    s32 zero = '0';

    while (isdigit(*text) != 0) {
        number = number * 10;
        number = (number - zero) + (*(text++));
    }
    *value = number;
    return text;
}


/* reads a hexadecimal number */
s8 *func_00185400(s8 *s, s32 *value) {
    s32 n = 0;

    while (isxdigit(*s)) {
        if (isdigit(*s)) {
            s32 t;

            n <<= 4;
            t = n - 0x30;
            n = t + *s++;
        } else {
            n <<= 4;
            n += -0x37 + toupper(*s++);
        }
    }
    *value = n;
    return s;
}
