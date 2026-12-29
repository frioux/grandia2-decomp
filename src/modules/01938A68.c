#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_019346C0(s32);
extern s32 func_01934A48(s32);
extern s32 func_01934B28(s32);
extern s32 func_019385D8(s32);
extern s32 func_01938968(s32);
extern s32 func_01939B40();
extern s32 func_01939DC8(s32);
extern s32 func_01939EA0(s32);
extern s32 func_0193A1D0(s32, s32);
extern s32 func_0193A338(s32);
extern s32 func_0193A4A8();
extern s32 func_0193A578();
extern s32 func_0193A5D8();
extern s32 func_0193A660();

void func_01938A68(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(func_019346C0(a0))) return;
            CameraStart(0, 64, a0, func_0193A4A8);
            M(s32, a0, 0x118) = func_0010F410(0x798);
            v4 = M(s32, a0, 0x118);
            v10 = 0;
            while (v10 < 10) {
                ((struct { u8 pad[244]; struct { s32 a; u8 p[12]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            v10 = 0;
            while (v10 < 64) {
                ((struct { u8 pad[0x194]; struct { s32 a; u8 p[20]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            M(s32, v4, 0xf0) = 0;
            M(s32, v4, 0x794) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_019385D8(a0);
            if (M(s32, a0, 0x4c) < 33) {
                func_0010D370(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                func_0010D370(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0x794))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x58) != *(s32 *)a0) {
                M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            }
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(f32, v4, 0xe8) = 1.0f;
            M(s32, v4, 0xec) = 0;
            M(s32, a0, 0x104) = func_01939B40;
            M(s32, v4, 0xe0) = func_001217A0(0x30000);
            M(s32, v4, 0xe4) = func_001217A0(0x30000);
            func_00121B18(M(s32, v4, 0xe0), 1.0f, -0.4f, -0.9f, 0.6f);
            func_00121B18(M(s32, v4, 0xe4), 1.0f, -0.4f, -0.9f, 0.6f);
            func_00121B68(M(s32, v4, 0xe0), 1.5e+02f, 8e+02f);
            func_00121B68(M(s32, v4, 0xe4), 1.5e+02f, 8e+02f);
            M(s32, v4, 0xdc) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) >= 17) {
                if (M(f32, v4, 0xec) < 1.0f) {
                    M(f32, v4, 0xec) = (M(f32, v4, 0xec) + 0.03125f);
                    if ((((double)(M(f32, v4, 0xec))) > 1.0)) {
                        M(f32, v4, 0xec) = 1.0f;
                    }
                }
                M(f32, v4, 0xdc) = ((M(f32, v4, 0xec) * 0.5f) * (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.5f));
                if (((((f32)(syRand())) / 32768.0f) < 0.15f)) {
                    func_0193A1D0(a0, 34);
                }
                if (((((f32)(syRand())) / 32768.0f) < 0.15f)) {
                    func_0193A1D0(a0, 54);
                }
            }
            if (KeyListFind(a0, 3, 0)) {
                CameraStart(0, 48, a0, func_0193A578);
                M(f32, v4, 0xec) = 1.0f;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            M(f32, v4, 0xe8) = (M(f32, v4, 0xe8) + 0.03125f);
            M(f32, v4, 0xdc) = ((M(f32, v4, 0xe8) * 0.5f) * (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.5f));
            func_0193A1D0(a0, 34);
            func_0193A1D0(a0, 54);
            if (KeyListFind(a0, 3, 0)) {
                func_00117848(1, 0xfff0e0ff, 0xc060f0, 24);
                func_00126978(30, 4e+01f, 8.0f, 3e+01f, 8.0f, 0);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 3:
            if (0.0f < M(f32, v4, 0xec)) {
                M(f32, v4, 0xec) = (M(f32, v4, 0xec) - 0.015625f);
                if (M(f32, v4, 0xec) <= 0.0f) {
                    M(s32, v4, 0xec) = 0;
                    M(s32, v4, 0xdc) = 0;
                    func_00121848(M(s32, v4, 0xe0));
                    func_00121848(M(s32, v4, 0xe4));
                } else {
                    M(f32, v4, 0xdc) = (M(f32, v4, 0xec) * (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.5f));
                }
            }
            if (M(s32, a0, 0x4c) < 17) {
                if (M(s32, a0, 0x4c) == 15) {
                    CameraStart(0, 0, a0, func_0193A5D8);
                    func_01939DC8(a0);
                } else if (M(s32, a0, 0x4c) == 16) {
                    func_0010D370(a0, 2, 1.0f);
                    CameraStart(0, 0x100, a0, func_0193A660);
                }
            } else {
                v10 = 0;
                while (v10 < 10) {
                    if (((struct { u8 pad[244]; struct { s32 a; u8 p[12]; } e[1]; } *)v4)->e[v10].a < 4) break;
                    v10 = (v10 + 1);
                }
                if (v10 >= 10) {
                    func_00126978(30, 8.0f, 0.0f, 8.0f, 0.0f, 0);
                    M(s32, a0, 0x104) = 0;
                    CameraStart(1, 64, a0, 0);
                    func_0010C908(a0, (M(f32, a0, 0x44) + 0.5f));
                    M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                    M(f32, a0, 0x40) = M(f32, a0, 0x44);
                    M(s32, a0, 0x34) = 0;
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                }
            }
            break;
        }
        if (0.0f < M(f32, v4, 0xdc)) {
            func_00121AB0(M(s32, v4, 0xe0), M(f32, v4, 0xdc));
            func_00121AB0(M(s32, v4, 0xe4), M(f32, v4, 0xdc));
            v10 = UnitPartPosition(*(s32 *)a0, 34);
            func_00121A68(M(s32, v4, 0xe0), *(f32 *)v10, (1.0f < M(f32, v10, 0x4) ? M(f32, v10, 0x4) : 1.0f), M(f32, v10, 0x8));
            v10 = UnitPartPosition(*(s32 *)a0, 54);
            func_00121A68(M(s32, v4, 0xe4), *(f32 *)v10, (1.0f < M(f32, v10, 0x4) ? M(f32, v10, 0x4) : 1.0f), M(f32, v10, 0x8));
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) < 32) {
                func_0010D370(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                func_0010D370(a0, 3, 1.0f);
            } else if (M(s32, a0, 0x4c) == 32) {
                func_0010D370(0, 7, 1.0f);
            } else if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                func_0010C988(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            func_01934B28(a0);
            func_01934A48(a0);
            func_01938968(a0);
        }
        return;
    }
    func_01939EA0(a0);
    func_0193A338(a0);
}
