#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


s32 func_016B2738(s32 a0) {
    s32 v4;
    f32 v8;
    s32 vC;
    v4 = 0;
    switch (M(s32, a0, 0x78)) {
    case 0:
        vC = a0;
        M(u32, vC, 0x14) = 0xffffffff;
        M(s32, vC, 0x18) = 0;
        vC = (vC + 28);
        M(u32, vC, 0x14) = 0xffffffff;
        M(s32, vC, 0x18) = 0;
        vC = (vC + 28);
        M(u32, vC, 0x14) = 0xffffffff;
        M(s32, vC, 0x18) = 0;
        vC = (vC + 28);
        M(u32, vC, 0x14) = 0xffffffff;
        M(s32, vC, 0x18) = 0;
        M(s32, a0, 0x74) = 0;
        M(s32, a0, 0x78)++;
    case 1:
        if (M(s32, a0, 0x74) < 31) {
            v8 = ((njCos((((M(s32, a0, 0x74)) * 0x8000) / 30)) * -0.5f) + 0.5f);
            M(f32, a0, 0x90) = (v8 * 1.3e+02f);
            M(s32, a0, 0xa0) = ((s32)(v8 * 16384.0f));
            if (!((M(s32, a0, 0x74) != 10) || ((M(s32, a0, 0x80)) & 2))) {
                M(s32, (a0 + 168), 0x70) = 11;
            }
        } else {
            M(f32, a0, 0x90) = 1.3e+02f;
            M(s32, a0, 0x74) = 0;
            M(s32, a0, 0x78)++;
            if ((M(s32, a0, 0x80)) & 2) {
                SePlayHeld(0x684, 0);
                vC = 6;
                while (vC > 0) {
                    M(s32, a0, 0x70) = 21;
                    vC = (vC - 1);
                    a0 = (a0 - 168);
                }
                v4 = 1;
            }
        }
        break;
    case 2:
        M(f32, a0, 0x90) = 1.3e+02f;
        break;
    }
    return v4;
}
