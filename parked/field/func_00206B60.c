#include "common.h"

/* reads a hexadecimal number */
s8 *func_00206B60(s8 *text, s32 *value) {
    s32 number = 0;

    while ((*(s32 (**)(s32)) 0x1019C4)(*text) != 0) {
        if ((*(s32 (**)(s32)) 0x1019BC)(*text) != 0) {
            number = number * 16 - '0' + *text++;
        } else {
            number = number * 16 - ('A' - 10) + (*(s32 (**)(s32)) 0x1019A4)(*text++);
        }
    }
    *value = number;
    return text;
}
