#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern s32 func_015500B8(s32, s32);
extern s32 func_01550350(s32);
extern s32 func_01550948();
extern s32 func_015509D0(s32, s32, s32);
extern s32 func_01550B78(s32);

void FxMod155Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v4 = 1;
        M(s32, a0, 0xc) = 0;
        CameraStart(8, 120, M(s32, a0, 0x18), 0);
        M(s32, a0, 0x8)++;
    case 1:
        func_015500B8(a0, v4);
        if (!(*(s32 *)v4)) {
            M(s32, a0, 0x24) = func_01550948;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        break;
    case 3:
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        SePlayHeld(0x5e6, 0);
        SePlayHeld(0x5e7, 0);
        vC = *(s32 *)btlUnitsPtr;
        v10 = 0;
        v8 = 1;
        while ((u32)v8 < 0x1000) {
            if ((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v8) {
                func_015509D0(v4, *(s32 *)vC, v10);
                v10 = ((s32)(((f32)v10) + (((((f32)syRand()) / 32768.0f) * 12.0f) + 12.0f)));
            }
            v8 = (v8 << 1);
            vC = (vC + 0x254);
        }
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 4:
        v10 = 0;
        while (v10 < 12) {
            if (!((((struct { u8 pad[4]; struct { s32 a; u8 p[60]; } e[1]; } *)v4)->e[v10].a <= 0) || !(((struct { u8 pad[4]; struct { s32 a; u8 p[60]; } e[1]; } *)v4)->e[v10].a < 4))) break;
            v10 = (v10 + 1);
        }
        if (v10 == 12) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 5:
        if (M(s32, a0, 0xc) == 16) {
            v10 = 0;
            while (v10 < 12) {
                if (((struct { u8 pad[4]; struct { s32 a; u8 p[60]; } e[1]; } *)v4)->e[v10].a == 4) {
                    ((struct { u8 pad[4]; struct { s32 a; u8 p[60]; } e[1]; } *)v4)->e[v10].a++;
                }
                v10 = (v10 + 1);
            }
        } else if (M(s32, a0, 0xc) == 72) {
            SePlayHeld(0x5e8, 0);
            BtlFadeStart(1, 0xe0f0f0c0, 0x804000, 32);
            BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
        } else if (M(s32, a0, 0xc) >= 160) {
            CameraStart(1, 64, 0, 0);
            M(s32, a0, 0x24) = 0;
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 6:
        if (M(s32, a0, 0xc) >= 4) {
            *(s32 *)a0 = 0;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            func_01550350(v4);
            BattleFree(M(s32, a0, 0x14));
        }
        return;
    }
    func_01550B78(v4);
}
