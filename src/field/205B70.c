#include "common.h"

extern char D_00244A20[];

/* whether either of the two names differs from the game's */
s32 func_00205B70(u8 *data) {
    u8 *second = data + 0xE74;
    char *name = D_00244A20;
    s32 differs = 0;
    u32 i;

    for (i = 0; i < 0xE; i++) {
        if (data[i] ^ *name) {
            differs = 1;
        }
        if (second[i] ^ *name) {
            differs = 1;
        }
        name++;
    }
    return differs;
}
