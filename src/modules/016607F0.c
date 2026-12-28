#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_016607F0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    s32 v20;
    s32 v24;
    s32 v28;
    s32 v2C;
    f32 v30;
    vC = (a1 + 0x12c);
    v10 = (a1 + 0x9d0);
    v14 = (a1 + 0x10d0);
    while ((u32)v10 < v14) {
        *(f32 *)v10 = (((((f32)syRand()) / 32768.0f) * 0.5f) + 0.75f);
        v1C = ((s32)((((f32)syRand()) / 32768.0f) * 25.0f));
        v18 = *(s32 *)(M(s32, M(s32, (s32)((u8 *)&((struct { u8 b[88]; } *)vC)[v1C]), 0x54), 0x4));
        v20 = ((s32)(((f32)(M(u16, v18, 0x6))) * (((f32)syRand()) / 32768.0f)));
        switch ((((*(u16 *)v18) & 255) & 0xffff)) {
        case 41:
            v24 = 6;
            break;
        case 42:
            v24 = 7;
            break;
        }
        
v8 = (v18 + 8 + ((v24 * 4) * v20));

        njCalcPoint(((s32)((u8 *)&((struct { u8 b[88]; } *)vC)[v1C]) + 20), v8, (v10 + 4));
        v28 = ((s32)((((f32)syRand()) / 32768.0f) * 12743.0f));
        v2C = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
        v30 = (((((f32)syRand()) / 32768.0f) * 2.4f) + 2.8f);
        M(f32, v10, 0x10) = ((njCos(v28) * njCos(v2C)) * v30);
        M(f32, v10, 0x14) = (njSin(v28) * v30);
        M(f32, v10, 0x18) = ((njCos(v28) * njSin(v2C)) * v30);
        v10 = (v10 + 28);
    }
}
