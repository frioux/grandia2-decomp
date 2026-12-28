/* score 430: chained float-to-byte stores have one register move fewer than the disc */
#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010064C[];
extern u8 D_0010816C[];
extern u8 D_00108170[];
extern s32 func_017F1500(s32, s32);

void func_017F1CB0(s32 a0) {
    s32 pad4;
    s32 pad8;
    s32 padC;
    s32 v10[4];
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v20;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v24;
    s32 v28;
    switch (M(s32, a0, 0x4)) {
    case 1:
        v20.w = 0xfff0e0e0;
        v24.w = 0xf00000;
        break;
    case 2:
    default:
        v20.w = 0xffe0e0f0;
        v24.w = 0x2010d0;
        break;
    }
    (*(s32 (**)(s32, s32))D_0010816C)(((u8 *)v10), (((M(s32, a0, 0x14)) * 2) + 2));
    v28 = 0;
    while (((M(s32, a0, 0x14)) + 1) > v28) {
        M(s8, (s32)((u8 *)&((struct { u8 b[8]; } *)v10[1])[v28]), 0x3) = M(s8, ((s32)((u8 *)&((struct { u8 b[8]; } *)v10[1])[v28]) + 4), 0x3) = ((s32)(((f32)v24.b[3]) + (((f32)(v20.b[3] - v24.b[3])) * (((f32)((M(s32, a0, 0x14)) - v28)) / ((f32)(M(s32, a0, 0x14)))))));
        M(s8, (s32)((u8 *)&((struct { u8 b[8]; } *)v10[1])[v28]), 0x2) = M(s8, ((s32)((u8 *)&((struct { u8 b[8]; } *)v10[1])[v28]) + 4), 0x2) = ((s32)(((f32)v24.b[2]) + (((f32)(v20.b[2] - v24.b[2])) * (((f32)((M(s32, a0, 0x14)) - v28)) / ((f32)(M(s32, a0, 0x14)))))));
        M(s8, (s32)((u8 *)&((struct { u8 b[8]; } *)v10[1])[v28]), 0x1) = M(s8, ((s32)((u8 *)&((struct { u8 b[8]; } *)v10[1])[v28]) + 4), 0x1) = ((s32)(((f32)v24.b[1]) + (((f32)(v20.b[1] - v24.b[1])) * (((f32)((M(s32, a0, 0x14)) - v28)) / ((f32)(M(s32, a0, 0x14)))))));
        *(s8 *)((u8 *)&((struct { u8 b[8]; } *)v10[1])[v28]) = *(s8 *)((s32)((u8 *)&((struct { u8 b[8]; } *)v10[1])[v28]) + 4) = ((s32)(((f32)v24.b[0]) + (((f32)((*(u8 *)&v20.w) - v24.b[0])) * (((f32)((M(s32, a0, 0x14)) - v28)) / ((f32)(M(s32, a0, 0x14)))))));
        v28 = (v28 + 1);
    }
    func_017F1500(a0, ((u8 *)v10));
    (*(s32 (**)(s32, s32, s32))D_0010064C)(((u8 *)v10), ((M(s32, a0, 0x14)) * 2), 98);
    (*(s32 (**)(s32))D_00108170)(((u8 *)v10));
}
