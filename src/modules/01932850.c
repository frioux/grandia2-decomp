#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_00108050[];
extern u8 D_00108068[];
extern u8 D_00108074[];
extern u8 D_0010833C[];
extern u8 D_00108374[];
extern u8 D_0010838C[];

void func_01932850(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(f32, a0, 0x3c) = 0.5f;
            if (((M(s32, a0, 0x1c0)) & 6)) {
                if (*(s32 *)(*(s32 *)D_0010833C) < 12) {
                    M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) | 8);
                }
                (*(s32 (**)(s32, s32))D_00108050)(a0, 66);
                return;
            }
            M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffff7);
            M(s32, a0, 0x54)++;
            break;
        case 1:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                vC = a0;
                v8 = 0;
                while (v8 < 3) {
                    if (*(s32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)D_0010838C))[*(s32 *)vC]) > 0) break;
                    v8 = (v8 + 1);
                    vC = (vC + 0x254);
                }
                if (v8 < 3) {
                    (*(s32 (**)(s32, s32, s32))D_00108074)(vC, ((s32)(((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 5.0f) + 5.5f)), 7);
                    return;
                } else {
                    (*(s32 (**)(s32))D_00108068)(a0);
                    vC = (a0 + 0x254);
                    v8 = 0;
                    while (v8 < 2) {
                        if (!((M(s32, vC, 0x48) != 126) || ((M(s32, vC, 0x1c0)) & 6))) {
                            (*(s32 (**)(s32))D_00108068)(vC);
                        }
                        v8 = (v8 + 1);
                        vC = (vC + 0x254);
                    }
                }
            }
            break;
        }
        break;
    case 1:
        if (M(s32, a0, 0x4c) >= 129) {
            *(s32 *)(*(s32 *)D_00108374) = 1;
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
        }
        break;
    }
}
