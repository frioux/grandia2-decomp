#include "common.h"

extern char D_0018CD70[];

/* whether either of the two names differs from the game's */
s32 CardWrongGameName(u8 *data) {
    u8 *second = data + 0xE74;
    char *name = D_0018CD70;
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
