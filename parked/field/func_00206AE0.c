#include "common.h"

/* reads a decimal number */
s8 *func_00206AE0(s8 *text, s32 *value) {
    s32 number = 0;

    while ((*(s32 (**)(s32)) 0x1019BC)(*text) != 0) {
        number = number * 10 - '0' + *text++;
    }
    *value = number;
    return text;
}
