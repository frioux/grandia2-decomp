#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01670120(s32);
extern s32 func_01670670(s32);
extern s32 func_01671408();
extern s32 func_01672288(s32);
extern s32 func_016729C8(s32);
extern s32 func_016730D0(s32);
extern s32 BtlMod167CameraShot2();
extern s32 BtlMod167CameraShot3();
extern s32 BtlMod167CameraShot4();
extern s32 BtlMod167CameraShot();
extern s32 FxMod167Spawn3(s32, s32, s32, s32);
extern s32 func_01674C18(s32);

void FxMod167Update(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20[4];
    f32 v30[4];
    s32 v40;
    s32 v44;
    s32 pad48;
    s32 pad4C;
    f32 v50[4];
    v4 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v4, 0x14) = 1;
        M(s32, v4, 0x1c) = M(s32, M(s32, a0, 0x18), 0x58);
        M(s32, a0, 0xc) = 0;
        if (!((*(s32 *)(*(s32 *)gSpecialBattlePtr) != 9) || (*(s32 *)(M(s32, a0, 0x18)) != 4))) {
            CameraStart(0, 128, M(s32, a0, 0x18), BtlMod167CameraShot);
        } else {
            CameraStart(4, 128, M(s32, a0, 0x18), 0);
        }
        M(s32, a0, 0x8)++;
    case 1:
    case 2:
        func_01670120(v4);
        if (M(s32, a0, 0xc) == 64) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (!((M(s32, a0, 0x8) != 2) || M(s32, v4, 0x14))) {
            M(s32, a0, 0x24) = func_01671408;
            M(f32, v4, 0x20) = 1.0f;
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x18) = 0;
            CameraStart(0, 224, M(s32, a0, 0x18), BtlMod167CameraShot2);
            SePlayHeld(0x663, 0);
            SePlayHeld(0x664, 0);
        }
        break;
    case 3:
        if (M(s32, v4, 0x18) < 11) {
            if (M(s32, a0, 0xc) >= 8) {
                v40 = ((s32)(((((f32)syRand()) / 32768.0f) * 8192.0f) + 4096.0f));
                v30[0] = njCos(v40);
                v30[1] = njSin(v40);
                v40 = ((s32)((((f32)syRand()) / 32768.0f) * 21845.0f));
                v30[2] = (v30[0] * njCos((M(s32, M(s32, a0, 0x18), 0xa8) + ({ v40 + 0x5556; }))));
                v30[0] = (v30[0] * njSin((M(s32, M(s32, a0, 0x18), 0xa8) + ({ v40 + 0x5556; }))));
                if ((((f32)syRand()) / 32768.0f) < 0.5f) {
                    SePlayEx(0x665, 8, ((v40 + 0x5556) / 0x100), 0);
                } else {
                    SePlayEx(0x666, 8, ((v40 + 0x5556) / 0x100), 0);
                }
                *(Block12 *)((u8 *)v10) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x1c)]), 128);
                v40 = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
                v10[0] = (v10[0] + (njSin(v40) * ((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x70) - 5e+01f) + ((((f32)syRand()) / 32768.0f) * 1e+02f))));
                v10[2] = (v10[2] + (njCos(v40) * ((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x70) - 5e+01f) + ((((f32)syRand()) / 32768.0f) * 1e+02f))));
                *(s32 *)&v10[1] = 0;
                *(Block12 *)((u8 *)v20) = M(Block12, M(s32, a0, 0x18), 128);
                v20[0] = (v20[0] + (v30[0] * 5e+01f));
                v20[2] = (v20[2] + (v30[2] * 5e+01f));
                FxMod167Spawn3(v4, ((u8 *)v10), ((u8 *)v20), ((u8 *)v30));
                M(s32, v4, 0x18)++;
                M(s32, a0, 0xc) = 0;
            }
        } else {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 4:
        if (M(s32, a0, 0xc) >= 72) {
            *(Block12 *)((u8 *)v10) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x1c)]), 128);
            v44 = ((s32)((((double)atan2f((M(f32, M(s32, a0, 0x18), 0x80) - v10[0]), (M(f32, M(s32, a0, 0x18), 0x88) - v10[2]))) * 65536.0) / 6.283184));
            v10[0] = (v10[0] + (njSin(v44) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x70) + 1e+02f)));
            v10[2] = (v10[2] + (njCos(v44) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x70) + 1e+02f)));
            *(s32 *)&v10[1] = 0;
            v40 = 0;
            while (v40 < 5) {
                v44 = (v40 & 1 ? 0x3000 : 0x1000);
                v50[0] = njCos(v44);
                v50[1] = njSin(v44);
                v44 = (s32)((u8 *)&((struct { u8 pad[0x5556]; struct { u8 b[0x1555]; } e[1]; } *)(M(s32, M(s32, a0, 0x18), 0xa8)))->e[v40]);
                v50[2] = (v50[0] * njCos(v44));
                v50[0] = (v50[0] * njSin(v44));
                if ((((f32)syRand()) / 32768.0f) < 0.5f) {
                    SePlayEx(0x665, 8, (((v44 - (M(s32, M(s32, a0, 0x18), 0xa8))) & 0xffff) / 0x100), 0);
                } else {
                    SePlayEx(0x666, 8, (((v44 - (M(s32, M(s32, a0, 0x18), 0xa8))) & 0xffff) / 0x100), 0);
                }
                *(Block12 *)((u8 *)v20) = M(Block12, M(s32, a0, 0x18), 128);
                v20[0] = (v20[0] + (v50[0] * 5e+01f));
                v20[2] = (v20[2] + (v50[2] * 5e+01f));
                FxMod167Spawn3(v4, ((u8 *)v10), ((u8 *)v20), ((u8 *)v50));
                v40 = (v40 + 1);
            }
            CameraStart(0, 34, M(s32, a0, 0x18), BtlMod167CameraShot3);
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 5:
        if (M(s32, a0, 0xc) == 30) {
            CameraStart(0, 160, M(s32, a0, 0x18), BtlMod167CameraShot4);
        } else if (M(s32, a0, 0xc) == 210) {
            M(s32, a0, 0x8)++;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        break;
    case 6:
        M(f32, v4, 0x20) = (M(f32, v4, 0x20) - 0.015625f);
        if (M(f32, v4, 0x20) <= 0.0f) {
            *(s32 *)a0 = 0;
            M(s32, a0, 0x24) = 0;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            CameraStart(1, 64, 0, 0);
            func_01670670(a0);
            return;
        }
        break;
    }
    func_01672288(v4);
    func_016729C8(a0);
    func_016730D0(v4);
    func_01674C18(v4);
}
