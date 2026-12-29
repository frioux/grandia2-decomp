#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod16ACameraShot(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = 4e+02f;
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = 1.4e+02f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a0, 0x4c) = 0x4000;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x8000) & 0xffff);
        M(s32, a0, 0x54) = 0;
        if (*(s32 *)(M(s32, a1, 0xc)) >= 4) {
            vC = *(s32 *)(M(s32, M(s32, a1, 0xc), 0x120));
        } else {
            vC = 0;
        }
        switch (vC) {
        case 111:
            M(f32, a0, 0x34) = (*(f32 *)v8 + (njSin(M(s32, M(s32, a1, 0xc), 0xa8)) * 3e+02f));
            M(f32, a0, 0x38) = 3e+02f;
            M(f32, a0, 0x3c) = (M(f32, v8, 0x8) + (njCos(M(s32, M(s32, a1, 0xc), 0xa8)) * 3e+02f));
            break;
        case 163:
            M(f32, a0, 0x38) = 3e+02f;
            M(s32, a0, 0x50) = (((M(s32, a0, 0x50)) - 0x4000) & 0xffff);
            break;
        case 162:
            M(f32, a0, 0x38) = 3e+02f;
            M(s32, a0, 0x50) = (((M(s32, a0, 0x50)) + 0x4000) & 0xffff);
            break;
        }
        M(s32, a1, 0x8)++;
    }
}
