/* score 3425 (1164 bytes, disc 1244); o0.py's reading, not yet hand-finished */
#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010190C[];
extern u8 D_00101970[];
extern u8 D_001082F8[];
extern u8 D_00108338[];

s32 func_01591690(f32 a0, f32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    s32 v20[4];
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    s32 pad40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    s32 v50;
    s32 v54;
    s32 v58;
    s32 v5C;
    s32 v60;
    v14 = 0;
    v50 = ((u8 *)v20);
    vC = ((*(s32 *)D_001082F8) + 0x1bf0);
    v8 = *(s32 *)D_001082F8;
    v10 = 1;
    while ((u32)v8 < vC) {
        if (!(!((*(s32 *)(*(s32 *)D_00108338)) & v10) || !(!(M(f32, v8, 0x80) == a0) || !(M(f32, v8, 0x88) == a1)))) {
            *(s32 *)v50 = ((s32)((((double)(*(f32 (**)(f32, f32))D_0010190C)((M(f32, v8, 0x80) - a0), (M(f32, v8, 0x88) - a1))) * 65536.0) / 6.283184));
            v50 = (v50 + 4);
            v14 = (v14 + 1);
        }
        v8 = (v8 + 0x254);
        v10 = (v10 << 1);
    }
    switch (v14) {
    case 0:
    case 1:
        return ((((s32)((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 16384.0f)) + 0x6000) & 0xffff);
    case 2:
        return ((v20[0] + 0x1000) & 0xffff);
    default:
        v54 = 0;
        while ((v14 - 1) > v54) {
            v58 = (v54 + 1);
            while (v58 < v14) {
                if (*(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[v58]) < *(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[v54])) {
                    v60 = *(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[v54]);
                    *(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[v54]) = *(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[v58]);
                    *(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[v58]) = v60;
                }
                v58 = (v58 + 1);
            }
            v54 = (v54 + 1);
        }
        *(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[v14]) = (v20[0] + 0x10000);
        v60 = (v20[1] - v20[0]);
        v5C = 0;
        v54 = 1;
        while (v54 < v14) {
            if (((*(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[(v54 + 1)])) - (*(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[v54]))) > v60) {
                v60 = ((*(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[(v54 + 1)])) - (*(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[v54])));
                v5C = v54;
            }
            v54 = (v54 + 1);
        }
        return (((((*(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[v5C])) + (*(s32 *)((u8 *)&((struct { u8 b[4]; } *)((u8 *)v20))[(v5C + 1)]))) / 2) + 0x8000) & 0xffff);
    }
}
