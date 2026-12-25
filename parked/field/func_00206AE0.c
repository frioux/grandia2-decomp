#include "common.h"

/* reads a decimal number */
s8 *func_00206AE0(s8 *text, s32 *value) {
    s32 number = 0;

    while ((*(s32 (**)(s32)) 0x1019BC)(*text) != 0) {
//{
        number = number * 10 - '0' + *text++;
//|
        s8 c = *text++;

        number = number * 10 - '0' + c;
//|
        number = number * 10 - '0' + text++[0];
//}
    }
    *value = number;
    return text;
}
