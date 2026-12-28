#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 D_0010830C[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];

void func_01850260(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        if (!(func_00158A78(a0))) break;
        M(s32, a0, 0x248) = 3;
        M(s32, a0, 0xe4) = 0;
        M(s32, a0, 0x50)++;
        M(s32, a0, 0x54) = 0;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0x100;
            if (((M(s32, a0, 0x64)) & 0x200)) {
                if ((njSqrt((((M(f32, v4, 0x80) - M(f32, a0, 0x80)) * (M(f32, v4, 0x80) - M(f32, a0, 0x80))) + ((M(f32, v4, 0x88) - M(f32, a0, 0x88)) * (M(f32, v4, 0x88) - M(f32, a0, 0x88))))) > ((M(f32, a0, 0x70) + M(f32, v4, 0x70)) + ((f32)(((struct { u8 pad[252]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a))))) {
                    func_001206A8(a0, 0, 1.0f, 1.0f, 1.0f);
                    SePlay(27, (a0 + 128));
                    M(s32, a0, 0xc) = 0;
                    M(s32, a0, 0x4c) = 0;
                }
            }
            M(s32, a0, 0x28) = M(s32, v8, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v8, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            func_0012F5B8(*(s32 *)a0);
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) < 16) {
                if (M(s32, a0, 0x4c) >= 14) {
                    M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, v4, 0x80) - M(f32, a0, 0x80)), (M(f32, v4, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
                    vC = (njSqrt((((M(f32, v4, 0x80) - M(f32, a0, 0x80)) * (M(f32, v4, 0x80) - M(f32, a0, 0x80))) + ((M(f32, v4, 0x88) - M(f32, a0, 0x88)) * (M(f32, v4, 0x88) - M(f32, a0, 0x88))))) - ((M(f32, a0, 0x70) + M(f32, v4, 0x70)) + ((f32)(((struct { u8 pad[252]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a))));
                    njPushMatrixEx();
                    vC = (vC * 0.1f);
                    v10 = 0;
                    while (v10 < 10) {
                        BtlUnitMoveClamped(a0, (njSin(M(s32, a0, 0xa8)) * vC), (njCos(M(s32, a0, 0xa8)) * vC));
                        v10 = (v10 + 1);
                    }
                    njPopMatrixEx();
                    func_001206A8(a0, 0, 1.0f, 1.0f, 1.0f);
                    M(s32, a0, 0x54)++;
                }
            } else {
                if (func_0012A490(a0)) {
                    M(s32, a0, 0x54)++;
                }
                M(s32, a0, 0x6c)--;
                if (M(s32, a0, 0x6c) <= 0) {
                    func_0012E220(a0, (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f));
                }
            }
            break;
        case 2:
            M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) | 1);
            M(s32, a0, 0x28) = M(s32, v8, 0x34);
            M(s32, a0, 0x2c) = M(s32, v8, 0x48);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x5c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            func_0010C908(a0, M(f32, a0, 0xe4));
            M(f32, a0, 0x108) = ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f));
            if (12.0f < M(f32, a0, 0x108)) {
                M(f32, a0, 0x108) = 12.0f;
            }
            M(f32, a0, 0x10c) = (M(f32, a0, 0x108) * 0.03125f);
            M(s32, a0, 0x54)++;
        case 3:
            if (M(f32, a0, 0xc) < 1.0f) {
                M(f32, a0, 0xc) = (M(f32, a0, 0xc) + 0.0625f);
                if (1.0f < M(f32, a0, 0xc)) {
                    M(f32, a0, 0xc) = 1.0f;
                }
            }
            func_0010C1B0(a0);
            if (((M(s32, v4, 0x64)) & 4)) {
                M(s32, v4, 0x64) = ((M(s32, v4, 0x64)) & 0xfffffffb);
                func_0012A5B0(a0, M(s32, a0, 0xa8), M(f32, a0, 0x108), 3);
                M(s32, v4, 0x64) = ((M(s32, v4, 0x64)) | 4);
            } else {
                func_0012A5B0(a0, M(s32, a0, 0xa8), M(f32, a0, 0x108), 3);
            }
            M(f32, a0, 0x108) = (M(f32, a0, 0x108) - M(f32, a0, 0x10c));
            if (M(f32, a0, 0x108) < 0.0f) {
                M(s32, a0, 0x108) = 0;
            }
            if (KeyListFind(a0, 1, 0)) {
                M(f32, a0, 0xc) = 1.0f;
                M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffffe);
                M(s32, a0, 0x248)--;
                if (func_0010C748(a0)) {
                    func_0011CE28(a0, v4, ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, v4, 0x80)), (M(f32, a0, 0x88) - M(f32, v4, 0x88))))) * 65536.0) / 6.283184)));
                }
                if (M(s32, a0, 0x248) <= 0) {
                    M(s32, a0, 0xc0) = 1;
                    M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
                } else {
                    M(f32, a0, 0xe4) = func_0010C130(a0, 4, 0);
                }
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x54) = 1;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x248) <= 0) {
            if (!(M(s32, a0, 0x54)) || (M(f32, a0, 0x38) == M(f32, a0, 0x40))) {
                if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                    func_0010C988(((u8 *)v20), 1);
                    M(f32, a0, 0x8c) = v20[0];
                    M(f32, a0, 0x94) = v20[1];
                }
                func_0011A2C8(a0, 128);
            }
        } else if (!(M(s32, a0, 0x54)) || (M(f32, a0, 0x38) >= M(f32, a0, 0xe4))) {
            if (*(s32 *)(*(s32 *)D_0010830C) <= 0) {
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                func_0011A2C8(a0, 128);
            } else {
                M(s32, a0, 0x50) = 1;
                if ((njSqrt((((M(f32, v4, 0x80) - M(f32, a0, 0x80)) * (M(f32, v4, 0x80) - M(f32, a0, 0x80))) + ((M(f32, v4, 0x88) - M(f32, a0, 0x88)) * (M(f32, v4, 0x88) - M(f32, a0, 0x88))))) < ((M(f32, a0, 0x70) + M(f32, v4, 0x70)) + 2e+02f))) {
                    M(s32, a0, 0x54) = 2;
                } else {
                    M(s32, a0, 0x54) = 0;
                }
            }
        }
        break;
    }
}
