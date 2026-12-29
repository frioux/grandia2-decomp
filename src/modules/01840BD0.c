#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 D_00108354[];
extern s32 func_018408D0(s32);
extern s32 func_01840B48(s32);
extern s32 func_018418F8();
extern s32 func_01842798(s32, s32);
extern s32 func_018430A8(s32);
extern s32 func_01844320(s32);
extern s32 func_01844658(s32);
extern s32 func_01844870();

void func_01840BD0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            vC = ((*(s32 *)btlUnitsPtr) + 0x950);
            v14 = 0;
            v10 = 4;
            while (v10 < 12) {
                if (!((M(s32, vC, 0x48) < 64) || (*(s32 *)(M(s32, vC, 0x120)) != *(s32 *)v8))) {
                    v14 = (v14 + 1);
                }
                v10 = (v10 + 1);
                vC = (vC + 0x254);
            }
            if (v14 < 4) {
                v18 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)]);
                M(s32, a0, 0xc0) = 1;
                M(f32, a0, 0xc8) = (((f32)(M(s16, v18, 0x28))) * 0.0001f);
                M(Block12, a0, 140) = M(Block12, a0, 128);
                func_0011A2C8(a0, 128);
                return;
            }
            if (!(func_00158A78(a0))) return;
            M(s32, a0, 0x118) = func_0010F410(0xefc);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0xef4) = 4;
            v14 = (v4 + 0xd74);
            v18 = 0;
            while (v18 < 4) {
                *(s32 *)v14 = 0;
                v18 = (v18 + 1);
                v14 = (v14 + 96);
            }
            M(s32, v4, 0xd68) = 0;
            v18 = 0;
            while (v18 < 72) {
                ((struct { u8 pad[0x108]; struct { s32 a; u8 p[40]; } e[1]; } *)v4)->e[v18].a = 0;
                v18 = (v18 + 1);
            }
            M(s32, v4, 0xfc) = M(s32, a0, 0x58);
            M(s32, v4, 0xef8) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_018408D0(a0);
            func_0010C1B0(a0);
            if (M(s32, a0, 0x4c) < 33) {
                func_0010D370(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                func_0010D370(a0, 3, 1.0f);
                v18 = ((*(s32 *)btlUnitsPtr) + 0x950);
                v14 = 4;
                while (v14 < 12) {
                    if (!((M(s32, v18, 0x48) < 64) || (*(s32 *)(M(s32, v18, 0x120)) != *(s32 *)v8))) {
                        M(s32, v18, 0x8) = ((M(s32, v18, 0x8)) | 16);
                        M(f32, v18, 0xc) = 1.0f;
                    }
                    v14 = (v14 + 1);
                    v18 = (v18 + 0x254);
                }
            } else if (!(M(s32, v4, 0xef8))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            SePlayHeld(0xaac, (((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)])) + 128));
            M(s32, a0, 0x4c) = 0;
            func_01842798(a0, 0);
            func_01842798(a0, 1);
            func_01842798(a0, 2);
            func_01842798(a0, 3);
            func_0012B4D0(0);
            func_0012BD10(0.0f, 0.0f, 0.0f);
            *(s32 *)(*(s32 *)D_00108354) = 0;
            v18 = 0;
            while (v18 < 12) {
                M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v18]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v18]), 0x8)) & (-5));
                v18 = (v18 + 1);
            }
            M(s32, a0, 0x104) = func_018418F8;
            CameraStart(0, 224, a0, func_01844870);
            M(s32, a0, 0x54)++;
        case 1:
            break;
        case 2:
            SePlayHeld(0xaad, 0);
            func_00117848(1, 0xfffff0e0, 0xfff0e0, 16);
            M(s32, v4, 0x100) = func_001217A0(0x30000);
            func_00121A68(M(s32, v4, 0x100), M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0xfc)]), 0x80), 1.2e+02f, M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0xfc)]), 0x88));
            func_00121B18(M(s32, v4, 0x100), 1.0f, 2.0f, 0.5f, 0.2f);
            func_00121B68(M(s32, v4, 0x100), 2e+02f, 1e+03f);
            func_00125098(M(s32, v4, 0x100));
            M(s32, v4, 0x104) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            if (M(s32, a0, 0x4c) < 13) {
                v18 = 0;
                while (v18 < 6) {
                    func_01844320(a0);
                    v18 = (v18 + 1);
                }
                M(f32, v4, 0x104) = (((f32)(M(s32, a0, 0x4c))) / 12.0f);
            } else if (M(s32, a0, 0x4c) >= 33) {
                M(f32, v4, 0x104) = (M(f32, v4, 0x104) - 0.015625f);
                if (M(s32, a0, 0x4c) >= 97) {
                    func_00121848(M(s32, v4, 0x100));
                    M(s32, v4, 0x100) = -1;
                    M(s32, v4, 0x104) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            func_00121AB0(M(s32, v4, 0x100), M(f32, v4, 0x104));
            EnvShadowSetLightBlend(M(f32, v4, 0x104));
            break;
        case 4:
            v18 = 0;
            while (v18 < M(s32, v4, 0xef4)) {
                if (((struct { u8 pad[0xd74]; struct { s32 a; u8 p[92]; } e[1]; } *)v4)->e[v18].a) break;
                v18 = (v18 + 1);
            }
            if (v18 >= M(s32, v4, 0xef4)) {
                CameraStart(1, 64, 0, 0);
                func_0012B4D0(1);
                func_0012BD10(1.0f, 1.0f, 1.0f);
                *(f32 *)(*(s32 *)D_00108354) = 1.0f;
                v18 = 0;
                while (v18 < 12) {
                    M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v18]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v18]), 0x8)) | 4);
                    v18 = (v18 + 1);
                }
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 5:
            if (M(s32, a0, 0x4c) < 32) {
                func_0010D370(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                func_0010D370(a0, 3, 1.0f);
                v18 = ((*(s32 *)btlUnitsPtr) + 0x950);
                v14 = 4;
                while (v14 < 12) {
                    if (!((M(s32, v18, 0x48) < 64) || (*(s32 *)(M(s32, v18, 0x120)) != *(s32 *)v8))) {
                        M(f32, v18, 0xc) = 1.0f;
                    }
                    v14 = (v14 + 1);
                    v18 = (v18 + 0x254);
                }
            } else {
                func_0010D370(0, 7, 1.0f);
                M(s32, a0, 0x104) = 0;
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
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            M(Block12, a0, 140) = M(Block12, a0, 128);
            func_00158C98(a0);
            func_01840B48(a0);
        }
        return;
    }
    func_018430A8(a0);
    func_01844658(a0);
}
