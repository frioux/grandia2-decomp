#include "common.h"

/* skips blanks, an '=' and the blanks after it */

/* reads a decimal number */

/* reads a hexadecimal number */
char *func_00185400(char *p, s32 *out) {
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
