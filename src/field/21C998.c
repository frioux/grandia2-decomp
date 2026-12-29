#include "common.h"

typedef struct {
    s32 unk0;
    s32 color;
    s32 unk8;
    u16 unkC;
    u16 unkE;
    s16 unk10;
    s16 unk12;
} S249498;

extern S249498 D_249498;

S249498 *ChunkGetStripMaterial(u8 *data, s32 want) {
    s16 *p = (s16 *)data;
    s32 op;
    s32 code;
    s32 bits;
    s32 n = 0;

    for (code = *p++; code != 0xFF; code = *p++) {
        op = code & 0xFF;
        if (op < 8) {
            if (op == 1) {
                D_249498.unk12 = (code >> 8) & 0x3F;
            } else if (op == 2) {
                D_249498.unk10 = (code >> 8) & 0xF;
            } else if (op == 3) {
                D_249498.color = (D_249498.color & 0xFFFFFF) | ((code & 0x1F00) << 16);
            }
        } else if (op < 0x10) {
            if (op == 8) {
                D_249498.unkE = (code & 0xF0) | (*(u16 *)p >> 13);
                D_249498.unkC = *(u16 *)p++ & 0x1FFF;
            } else {
                p++;
            }
        } else if (op < 0x40) {
            bits = op - 0x10;
            p++;
            if (bits & 1) {
                D_249498.unk0 = *((s32 *)p)++;
            }
            if (bits & 2) {
                D_249498.unk8 = *(s32 *)p;
                p += 2;
            }
            if (bits & 4) {
                D_249498.color = *(s32 *)p;
                p += 2;
            }
        } else {
            if (n == want) {
                return &D_249498;
            }
            n++;
            p = p + *p + 1;
        }
    }
    return 0;
}
