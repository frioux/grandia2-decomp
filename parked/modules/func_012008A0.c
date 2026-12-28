/* score 3170 (1296 bytes, disc 1260); o0.py's reading, not yet hand-finished */
#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108064[];
extern u8 D_00108114[];
extern u8 D_001081D8[];
extern u8 D_001082F8[];
extern u8 D_0010833C[];
extern u8 D_00108368[];

void func_012008A0(s32 a0) {
    s32 v4;
    f32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    if (*(s32 *)(*(s32 *)D_0010833C) == 12) {
        v4 = M(s32, a0, 0x11c);
        if (*(s32 *)v4 > 0) {
            if (M(f32, v4, 0x4) < 1.0f) {
                M(f32, v4, 0x4) = (M(f32, v4, 0x4) - 0.0625f);
                if (M(f32, v4, 0x4) <= 0.0f) {
                    (*(s32 (**)(s32))D_001081D8)(M(s32, v4, 0x38));
                    *(s32 *)v4 = 0;
                }
            }
            switch (*(s32 *)v4) {
            case 1:
                M(f32, v4, 0x28) = (M(f32, v4, 0x28) + M(f32, v4, 0x8));
                if (5e+02f < M(f32, v4, 0x28)) {
                    M(f32, v4, 0x4) = 0.9375f;
                    *(s32 *)v4 = 2;
                }
            case 2:
            case 3:
                M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x18));
                M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x1c));
                M(f32, v4, 0x14) = (M(f32, v4, 0x14) + M(f32, v4, 0x20));
                M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) - 1.0f);
                if (M(f32, v4, 0x10) <= 1e+01f) {
                    if (1.0f <= M(f32, v4, 0x4)) {
                        M(f32, v4, 0x4) = 0.9375f;
                    }
                    *(s32 *)v4 = 3;
                    M(f32, v4, 0x18) = (M(f32, v4, 0x18) * 0.5f);
                    M(f32, v4, 0x20) = (M(f32, v4, 0x20) * 0.5f);
                    M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) * -0.3f);
                    M(f32, v4, 0x10) = (2e+01f - M(f32, v4, 0x10));
                }
                if (*(s32 *)v4 == 3) break;
                if (!((*(s32 *)(*(s32 *)D_00108368) != 128) || (M(s32, a0, 0x48) < 64))) {
                    vC = (*(s32 (**)(s32, s32))D_00108114)(M(s32, a0, 0x58), 1);
                    vC = (vC + 4);
                    vC = (vC + 4);
                    vC = (v4 + 12);
                    vC = (vC + 4);
                    vC = (vC + 4);
                    v8 = ((((*(f32 *)vC - *(f32 *)vC) * (*(f32 *)vC - *(f32 *)vC)) + ((*(f32 *)vC - *(f32 *)vC) * (*(f32 *)vC - *(f32 *)vC))) + ((*(f32 *)vC - *(f32 *)vC) * (*(f32 *)vC - *(f32 *)vC)));
                    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]);
                    if ((M(f32, vC, 0x70) * M(f32, vC, 0x70)) > v8) {
                        v10 = M(s32, a0, 0x48);
                        v14 = M(s32, a0, 0x74);
                        M(s32, a0, 0x48) = M(s32, v4, 0x30);
                        M(s32, a0, 0x74) = M(s32, v4, 0x34);
                        (*(s32 (**)(s32, s32, s32))D_00108064)(a0, vC, (((M(s32, v4, 0x24)) + 0x8000) & 0xffff));
                        M(s32, a0, 0x48) = v10;
                        M(s32, a0, 0x74) = v14;
                        if (M(s32, vC, 0x48) != 68) {
                            if (1.0f <= M(f32, v4, 0x4)) {
                                M(f32, v4, 0x4) = 0.9375f;
                            }
                            *(s32 *)v4 = 3;
                            M(f32, v4, 0x18) = (M(f32, v4, 0x18) * -0.5f);
                            M(f32, v4, 0x20) = (M(f32, v4, 0x20) * -0.5f);
                        }
                    }
                }
                break;
            }
        }
    }
}
