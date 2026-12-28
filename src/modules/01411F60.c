#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];

s32 func_01411F60(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    f32 v18;
    s32 v1C;
    v1C = a3;
    v10 = a2;
    v14 = (s32)((u8 *)&((struct { u8 b[20]; } *)a2)[a3]);
    v18 = 0;
    while (!(!(v18 <= M(f32, a1, 0x34)) || ((u32)v10 >= v14))) {
        if (v10 != a2) {
            v18 = (v18 + M(f32, (v10 + 0xffffffec), 0xc));
        }
        switch (*(s32 *)v10) {
        case 0:
            if (!(!((M(s32, a1, 0x204c)) & 4) || !(M(f32, v10, 0xc) == 0.0f))) {
                M(s32, v10, 0x8) = ((s32)((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 65536.0f));
                M(f32, v10, 0xc) = ((((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 0.4f) + 0.8f) * 64.0f);
                M(s32, v10, 0x4) = 20;
                (*(s32 *)v10)++;
            }
            break;
        case 1:
            if (M(s32, v10, 0x4) > 0) {
                M(s32, v10, 0x4)--;
            } else {
                M(f32, v10, 0x10) = 1.0f;
                (*(s32 *)v10)++;
            }
            break;
        case 2:
            break;
        case 10:
            if ((u32)(v10 + 20) < v14) {
                *(s32 *)(v10 + 20) = 10;
            }
            (*(s32 *)v10)++;
        case 11:
            if (0.0f < M(f32, v10, 0x10)) {
                M(f32, v10, 0x10) = (M(f32, v10, 0x10) - 0.03125f);
            } else {
                (*(s32 *)v10)++;
            }
            break;
        case 12:
            v1C = (v1C - 1);
            break;
        }
        v18 = (v18 + M(f32, v10, 0xc));
        v10 = (v10 + 20);
    }
    return (v1C - (a3 - ((s32)((v10 - a2) * 0xcccccccd) >> 2)));
}
