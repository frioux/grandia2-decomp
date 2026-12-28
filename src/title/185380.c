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

#define isxdigit_ (*(s32 (**)(s32))0x1019C4)
#define isdigit_ (*(s32 (**)(s32))0x1019BC)
#define toupper_ (*(s32 (**)(s32))0x1019A4)

/* reads a hexadecimal number */
s8 *func_00185400(s8 *s, s32 *value) {
    s32 n = 0;

    while (isxdigit_(*s)) {
        if (isdigit_(*s)) {
            s32 t;

            n <<= 4;
            t = n - 0x30;
            n = t + *s++;
        } else {
            n <<= 4;
            n += -0x37 + toupper_(*s++);
        }
    }
    *value = n;
    return s;
}
