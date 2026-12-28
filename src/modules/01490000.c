#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern s32 func_014909D8();

s32 func_01490000(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20;
    s32 v24;
    f32 v28;
    f32 v2C;
    f32 v30;
    f32 v34;
    s32 pad38;
    s32 pad3C;
    s32 v40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    f32 v50;
    f32 v54;
    f32 v58;
    M(s32, a0, 0x14) = func_0010F410(0x6f9c);
    v4 = M(s32, a0, 0x14);
    v8 = (v4 + 0x21c);
    vC = 0;
    while (vC < 32) {
        *(s32 *)v8 = 0;
        vC = (vC + 1);
        v8 = (v8 + 32);
    }
    vC = (v4 + 0x61c);
    v8 = 0;
    while (v8 < 0x140) {
        *(s32 *)vC = -1;
        v8 = (v8 + 1);
        vC = (vC + 28);
    }
    vC = (v4 + 0x291c);
    v8 = 0;
    while (v8 < 192) {
        *(s32 *)vC = -1;
        v8 = (v8 + 1);
        vC = (vC + 28);
    }
    vC = (v4 + 0x3e1c);
    v8 = 0;
    while (v8 < 240) {
        *(s32 *)vC = 0;
        v8 = (v8 + 1);
        vC = (vC + 52);
    }
    vC = *(s32 *)btlUnitsPtr;
    v8 = (v4 + 0x6edc);
    v40 = ((*(s32 *)btlUnitsPtr) + ((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254));
    v20 = M(f32, M(s32, a0, 0x18), 0x80);
    v24 = 0;
    v28 = M(f32, M(s32, a0, 0x18), 0x88);
    v50 = (M(f32, v40, 0x80) - v20);
    v54 = 0;
    v58 = (M(f32, v40, 0x88) - v28);
    njUnitVector(((u8 *)&v50));
    v2C = v50;
    v30 = v54;
    v34 = v58;
    v10 = 1;
    while (((u32)v10 < 0x1000)) {
        if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v10)) {
            (*(s32 (**)(s32, s32, s32))njDistanceP2LSlot)((vC + 128), ((u8 *)&v20), ((u8 *)&v50));
            *(f32 *)v8 = njSqrt((((M(f32, M(s32, a0, 0x18), 0x80) - v50) * (M(f32, M(s32, a0, 0x18), 0x80) - v50)) + ((M(f32, M(s32, a0, 0x18), 0x88) - v58) * (M(f32, M(s32, a0, 0x18), 0x88) - v58))));
            M(s32, v8, 0x4) = 0;
        } else {
            *(f32 *)v8 = -1.0f;
        }
        v10 = (v10 << 1);
        vC = (vC + 0x254);
        v8 = (v8 + 16);
    }
    return func_014909D8;
}
