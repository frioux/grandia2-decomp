#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];
extern u8 D_00101970[];
extern u8 D_00108114[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern s32 func_016D1DB0(s32, s32);

void func_016D14F0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    f32 v18;
    v4 = 0;
    while (v4 < 12) {
        if (((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)a0)->e[v4].a >= 0) {
            vC = (s32)((u8 *)&((struct { u8 pad[224]; struct { u8 b[0x1b8]; } e[1]; } *)a0)->e[v4]);
            v8 = 0;
            for (; v8 < 11; v8 = (v8 + 1), vC = (vC + 40)) {
                if (!(*(s32 *)vC)) {
                    continue;
                } else if (*(s32 *)vC == 1) {
                    if (M(f32, vC, 0xc) < 1.0f) {
                        M(f32, vC, 0xc) = (M(f32, vC, 0xc) + 0.125f);
                        if (1.0f < M(f32, vC, 0xc)) {
                            M(f32, vC, 0xc) = 1.0f;
                        }
                    }
                    M(f32, vC, 0x14) = (M(f32, vC, 0x14) + M(f32, vC, 0x1c));
                    if (M(f32, vC, 0x14) <= 0.0f) {
                        *(s32 *)vC = 2;
                    } else {
                        if (!(M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[v4]), 0x4))) {
                            v10 = (*(s32 (**)(s32, s32))D_00108114)(v4, 0);
                        } else {
                            v10 = (*(s32 (**)(s32, s32))D_00108114)(M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[v4]), 0x4), 0);
                        }
                        while (v10) {
                            v10 = (v10 + 16);
                            if (M(f32, v10, 0xc) <= 0.0f) {
                                if (M(f32, v10, 0xc) < 0.0f) {
                                    v10 = 0;
                                }
                                continue;
                            }
                            v14 = v10;
                            {
                                register f32 x = *(*(f32 **)&v14)++;
                                register f32 y = *(*(f32 **)&v14)++;
                                register f32 z = *(f32 *)v14;
                            
                                v14 = (vC + 16);
                                x -= *(*(f32 **)&v14)++;
                                y -= *(*(f32 **)&v14)++;
                                z -= *(f32 *)v14;
                                if (x * x + y * y + z * z < M(f32, v10, 0xc) * M(f32, v10, 0xc))
                                    *(s32 *)vC = 2;
                            }
                        }
                    }
                    if (*(s32 *)vC == 2) {
                        M(s32, vC, 0x4) = 0;
                        M(s32, vC, 0x8) = 0;
                        M(f32, vC, 0xc) = 1.0f;
                        M(s32, vC, 0x20) = ((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 65535.0f));
                        M(s32, vC, 0x24) = ((s32)(((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) - 0.5f) * 4096.0f));
                        M(f32, vC, 0x1c) = 8.0f;
                        func_016D1DB0(a0, vC);
                        v18 = (((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f);
                        if (v18 < 0.33f) {
                            (*(s32 (**)(s32, s32))D_00108140)(0x5ba, (vC + 16));
                        } else if (v18 < 0.66f) {
                            (*(s32 (**)(s32, s32))D_00108140)(0x5bb, (vC + 16));
                        } else {
                            (*(s32 (**)(s32, s32))D_00108140)(0x5bc, (vC + 16));
                        }
                    }
                } else {
                    M(s32, vC, 0x4)++;
                    M(s32, vC, 0x20) = ((M(s32, vC, 0x20)) + (M(s32, vC, 0x24)));
                    if (0.0f < M(f32, vC, 0x1c)) {
                        M(f32, vC, 0x14) = (M(f32, vC, 0x14) + M(f32, vC, 0x1c));
                        M(f32, vC, 0x1c) = (M(f32, vC, 0x1c) - 0.25f);
                    }
                    M(f32, vC, 0x8) = (*(f32 (**)(s32))D_00100A44)(((M(s32, vC, 0x4)) * 0x100));
                    M(f32, vC, 0xc) = (*(f32 (**)(s32))D_00100598)(((M(s32, vC, 0x4)) * 0x100));
                    if (M(f32, vC, 0xc) <= 0.0f) {
                        *(s32 *)vC = 0;
                    }
                }
            }
        }
        v4 = (v4 + 1);
    }
}
