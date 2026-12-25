#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_001005C0[];
extern u8 D_00100730[];
extern u8 D_00100A44[];
extern u8 D_00100A4C[];
extern u8 D_00100AA4[];

s32 func_01980EF8(s32 a0, s32 a1) {
    f32 v8;
    f32 vC;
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
    f32 v40;
    f32 v44;
    f32 v48;
    s32 pad4C;
    f32 v50;
    s32 v54;
    f32 v58;
    s32 pad5C;
    f32 v60;
    f32 v64;
    f32 v68;
    v10 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
    v8 = ((f32)(M(s16, v10, 0x20)));
    vC = ((f32)(M(s16, v10, 0x22)));
    if (((*(f32 (**)(f32))D_00100A4C)((((M(f32, a1, 0x80) - M(f32, a0, 0x80)) * (M(f32, a1, 0x80) - M(f32, a0, 0x80))) + ((M(f32, a1, 0x88) - M(f32, a0, 0x88)) * (M(f32, a1, 0x88) - M(f32, a0, 0x88))))) > (((M(f32, a0, 0x70) + v8) + vC) + M(f32, a1, 0x70)))) {
        return 0;
    }
    v20 = M(f32, a0, 0x80);
    v24 = 0;
    v28 = M(f32, a0, 0x88);
    v40 = (*(f32 (**)(s32))D_00100A44)(M(s32, a0, 0xa8));
    v44 = 0;
    v48 = (*(f32 (**)(s32))D_00100598)(M(s32, a0, 0xa8));
    (*(s32 (**)(s32))D_00100AA4)(((u8 *)&v40));
    v2C = v40;
    v30 = v44;
    v34 = v48;
    if (((*(f32 (**)(s32, s32, s32))D_001005C0)((a1 + 128), ((u8 *)&v20), 0) > (vC + M(f32, a1, 0x70)))) {
        return 0;
    }
    v50 = (M(f32, a1, 0x80) - M(f32, a0, 0x80));
    v54 = 0;
    v58 = (M(f32, a1, 0x88) - M(f32, a0, 0x88));
    v60 = v2C;
    v64 = v30;
    v68 = v34;
    if (((*(f32 (**)(s32, s32))D_00100730)(((u8 *)&v50), ((u8 *)&v60)) < 0.0f)) {
        return 0;
    }
    return 1;
}
