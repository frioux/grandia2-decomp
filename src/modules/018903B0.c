#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_0010190C[];
extern u8 D_00108050[];
extern u8 D_00108194[];
extern u8 D_001081A8[];
extern u8 D_001082F8[];
extern u8 D_0010830C[];
extern u8 D_00108320[];
extern s32 func_01890960(s32);

void func_018903B0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x120);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x58) >= 4) {
                M(s32, a0, 0x58) = (*(s32 (**)(s32, s32, s32))D_001081A8)(a0, 0, 0x1004);
                v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]);
            }
            M(s32, a0, 0x54)++;
        case 1:
            M(s32, a0, 0x74) = 5;
            M(s32, a0, 0xa8) = ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, v8, 0x80) - M(f32, a0, 0x80)), (M(f32, v8, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
            break;
        }
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(f32, a0, 0xcc) = ((((f32)(M(s32, a0, 0x158))) / *(f32 *)(*(s32 *)D_00108320)) / ((((f32)(*(s32 *)(*(s32 *)D_0010830C))) * 6e+01f) + 2.4e+02f));
            M(s32, a0, 0x54)++;
        case 1:
            (*(s32 (**)(s32))D_00108194)(a0);
            if (M(f32, a0, 0xc8) <= 0.5f) {
                if (M(s32, a0, 0x74) >= 5) {
                    func_01890960(a0);
                }
                if (M(f32, a0, 0xc8) <= 0.0f) {
                    M(Block12, a0, 140) = M(Block12, a0, 128);
                    M(s32, a0, 0x6c) = M(s32, a0, 0x200);
                    M(s32, a0, 0xc0) = 2;
                    M(f32, a0, 0xc8) = 1.0f;
                    M(s32, a0, 0xcc) = 0;
                    vC = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)]);
                    if (!(((M(s16, vC, 0x12) <= 0) || !((M(s16, vC, 0x12) > M(s32, a0, 0x13c)) || ((M(s32, a0, 0x1c0)) & 32))) && ((M(s16, vC, 0x14) <= 0) || !((M(s16, vC, 0x14) > M(s32, a0, 0x144)) || ((M(s32, a0, 0x1c0)) & 64))))) {
                        M(s32, a0, 0x74) = 0;
                        if (M(s32, a0, 0x58) >= 4) {
                            M(s32, a0, 0x58) = (*(s32 (**)(s32, s32, s32))D_001081A8)(a0, 0, 0x1004);
                        }
                    }
                    (*(s32 (**)(s32, s32))D_00108050)(a0, 164);
                }
            }
            break;
        }
        break;
    }
}
