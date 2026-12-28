#include "common.h"

/* skips to the first byte of a word, and returns where it ends */
s8 *func_001854A8(s8 *text, s8 **start) {
    while ((*(s32 (**)(s32)) 0x1019C0)(*text) == 0) {
        text++;
    }
    *start = text;
    while ((*(s32 (**)(s32)) 0x1019C4)(*text) != 0) {
        text++;
    }
    return text;
}
