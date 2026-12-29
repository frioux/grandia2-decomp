#include "common.h"

typedef struct {
    s32 unk0;
    s16 *code;
} S21CAE8Script;

typedef struct {
    u8 pad0[8];
    S21CAE8Script *script;
} S21CAE8;

s16 *ChunkFindStrip(S21CAE8 *arg0, s32 arg1) {
    s16 *p;
    s32 count;
    s32 op;

    if (arg0->script != 0) {
        p = arg0->script->code;
    } else {
        return 0;
    }
    count = 0;
    while ((op = *p) != 0xFF) {
        op &= 0xFF;
        if (op < 8) {
            p += 1;
        } else if (op < 0x10) {
            p += 2;
        } else if (op < 0x40) {
            p += 1;
            p = p + *p + 1;
        } else {
            if (count == arg1) {
                return p;
            }
            count++;
            p += 1;
            p = p + *p + 1;
        }
    }
    return 0;
}
