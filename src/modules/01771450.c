#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01771450(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    f32 v20[4];
    s32 v30;
    M(s32, a1, 0x3ec)++;
    M(s32, a1, 0x444)--;
    v18 = 0;
    v8 = M(s32, a1, 0x440);
    vC = (s32)((u8 *)&((struct { u8 b[116]; } *)(M(s32, a1, 0x440)))[M(s32, a1, 0x43c)]);
    while ((u32)v8 < vC) {
        switch (*(s32 *)v8) {
        case 0:
            if (M(s32, v8, 0x4) == M(s32, a1, 0x3ec)) {
                M(s32, v8, 0x4) = 0;
                (*(s32 *)v8)++;
            }
            break;
        case 1:
            M(s32, v8, 0x4)++;
            v1C = 0;
            v10 = (v8 + 20);
            v14 = (v8 + 116);
            while ((u32)v10 < v14) {
                switch (*(s32 *)v10) {
                case 0:
                    if (M(s32, v10, 0x4) == M(s32, v8, 0x4)) {
                        v30 = 0;
                        if (M(s32, a1, 0x3f0)) {
                            BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
                            M(s32, a1, 0x3f0) = 0;
                            v30 = 1;
                        }
                        if (M(s32, a1, 0x444) < 0) {
                            if (v30 == 1 || (((f32)syRand()) / 32768.0f) < 0.5f) {
                                v20[0] = (M(f32, v8, 0x8) + (njCos(M(s32, v10, 0x8)) * M(f32, v10, 0x10)));
                                v20[1] = (M(f32, v8, 0xc) + M(f32, v10, 0x18));
                                v20[2] = (M(f32, v8, 0x10) + (njSin(M(s32, v10, 0x8)) * M(f32, v10, 0x10)));
                                switch (((s32)((((f32)syRand()) / 32768.0f) * 3.0f))) {
                                case 0:
                                    SePlayHeld(0x7c6, ((u8 *)v20));
                                    break;
                                case 1:
                                    SePlayHeld(0x7c7, ((u8 *)v20));
                                    break;
                                case 2:
                                    SePlayHeld(0x7c8, ((u8 *)v20));
                                    break;
                                }
                                M(s32, a1, 0x444) = 10;
                            }
                        }
                        M(s32, v10, 0x4) = 0;
                        (*(s32 *)v10)++;
                    }
                    break;
                case 1:
                    M(s32, v10, 0x4)++;
                    if (M(s32, v10, 0x4) >= 60) {
                        (*(s32 *)v10)++;
                    }
                    break;
                case 2:
                    v1C = (v1C + 1);
                    break;
                }
                v10 = (v10 + 32);
            }
            if (v1C == 3) {
                (*(s32 *)v8)++;
            }
            break;
        case 2:
            v18 = (v18 + 1);
            break;
        }
        v8 = (v8 + 116);
    }
    if (v18 == M(s32, a1, 0x43c)) {
        CameraStart(1, 96, 0, 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    }
}
