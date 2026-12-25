#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A44[];

void func_016B2D50(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v8 = 0xffffff;
    vC = 0xffffff;
    if (!((M(s32, a0, 0x80)) & 1)) {
        M(s32, a0, 0x98) = ((M(s32, a0, 0x98)) + (M(s32, a0, 0x9c)));
        M(f32, a0, 0x90) = (((*(f32 (**)(s32))D_00100A44)(M(s32, a0, 0x98)) * 0.0f) + 1.3e+02f);
        M(s32, a0, 0xa0) = ((M(s32, a0, 0xa0)) + (M(s32, a0, 0xa4)));
    }
    switch (M(s32, a0, 0x78)) {
    case 0:
        M(s32, a0, 0x74) = 0;
        M(s32, a0, 0x78)++;
    case 1:
        if (M(s32, a0, 0x74) < 31) {
            vC = 0;
            v8 = ((255 - (((M(s32, a0, 0x74)) * 255) / 30)) * 0x1010101);
            if (M(s32, a0, 0x74) == 30) {
                M(s32, a0, 0x78)++;
            }
        }
    case 2:
        v4 = a0;
        M(s32, v4, 0x14) = v8;
        M(s32, v4, 0x18) = vC;
        v4 = (v4 + 28);
        M(s32, v4, 0x14) = v8;
        M(s32, v4, 0x18) = vC;
        v4 = (v4 + 28);
        M(s32, v4, 0x14) = v8;
        M(s32, v4, 0x18) = vC;
        v4 = (v4 + 28);
        M(s32, v4, 0x14) = v8;
        M(s32, v4, 0x18) = vC;
        break;
    }
}
