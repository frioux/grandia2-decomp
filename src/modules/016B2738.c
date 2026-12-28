#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00108140[];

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
            v8 = (((*(f32 (**)(s32))D_00100598)((((M(s32, a0, 0x74)) * 0x8000) / 30)) * -0.5f) + 0.5f);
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
                (*(s32 (**)(s32, s32))D_00108140)(0x684, 0);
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
