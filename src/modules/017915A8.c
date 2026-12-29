#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_017915A8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x14);
    v8 = (v4 + 72);
    if (*(s32 *)v8 <= 0) return;
    M(s32, v8, 0x1c) = ((M(s32, v8, 0x1c)) + 0x100);
    switch (*(s32 *)v8) {
    case 1:
        M(f32, v8, 0x14) = (njSin(((M(s32, v8, 0x4)) * 0x400)) * M(f32, v4, 0x44));
        M(f32, v8, 0x18) = (M(f32, v8, 0x18) - 0.014583333f);
        if (M(s32, v8, 0x4) >= 16) {
            M(s32, v8, 0x4) = 0;
            (*(s32 *)v8)++;
        }
        v10 = *(s32 *)btlUnitsPtr;
        v14 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]);
        vC = 0;
        while (vC < 12) {
            if (((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[vC].a > 0) {
                if ((njSqrt((((M(f32, M(s32, a0, 0x18), 0x80) - M(f32, v10, 0x80)) * (M(f32, M(s32, a0, 0x18), 0x80) - M(f32, v10, 0x80))) + ((M(f32, M(s32, a0, 0x18), 0x88) - M(f32, v10, 0x88)) * (M(f32, M(s32, a0, 0x18), 0x88) - M(f32, v10, 0x88))))) <= (M(f32, v8, 0x14) + 3e+01f))) {
                    if (vC == M(s32, M(s32, a0, 0x18), 0x58)) {
                        BtlHitResolve(M(s32, a0, 0x18), v10, ((s32)((((double)(atan2f((M(f32, M(s32, a0, 0x18), 0x80) - M(f32, v10, 0x80)), (M(f32, M(s32, a0, 0x18), 0x88) - M(f32, v10, 0x88))))) * 65536.0) / 6.283184)));
                    } else {
                        BtlHitResolve(M(s32, a0, 0x18), v10, ((s32)((((double)(atan2f((M(f32, v14, 0x80) - M(f32, v10, 0x80)), (M(f32, v14, 0x88) - M(f32, v10, 0x88))))) * 65536.0) / 6.283184)));
                    }
                    ((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = 0;
                }
            }
            vC = (vC + 1);
            v10 = (v10 + 0x254);
        }
        break;
    case 2:
        M(f32, v8, 0x14) = (M(f32, v8, 0x14) + (M(f32, v4, 0x44) / 128.0f));
        M(f32, v8, 0x18) = (M(f32, v8, 0x18) - 0.014583333f);
        if (M(f32, v8, 0x18) <= 0.0f) {
            *(s32 *)v8 = 0;
        }
        break;
    }
    M(s32, v8, 0x4)++;
}
