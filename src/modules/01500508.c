#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01500200(s32, s32);
extern s32 func_01500498(s32);
extern s32 FxMod150Draw();
extern s32 BtlMod150CameraShot();
extern s32 FxMod150Spawn(s32, s32);
extern s32 func_01500E80(s32);
extern s32 func_015019E8(s32);

void FxMod150Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        CameraStart(0, 120, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), BtlMod150CameraShot);
        *(s32 *)v4 = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_01500200(a0, v4);
        if (!(*(s32 *)v4)) {
            M(s32, a0, 0x24) = FxMod150Draw;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a0, 0x8) = 32;
        }
        break;
    case 32:
        break;
    case 33:
        SePlayHeld(0x5b9, 0);
        v8 = 0;
        while (v8 < 12) {
            if (((struct { u8 pad[4]; struct { s32 a; } e[1]; } *)v4)->e[v8].a >= 0) {
                ((struct { u8 pad[100]; struct { s32 a; } e[1]; } *)v4)->e[v8].a = 11;
                ((struct { u8 pad[52]; struct { s32 a; } e[1]; } *)v4)->e[v8].a = 0;
            } else {
                ((struct { u8 pad[100]; struct { s32 a; } e[1]; } *)v4)->e[v8].a = -1;
            }
            v8 = (v8 + 1);
        }
        M(s32, a0, 0x8)++;
    case 34:
        vC = 1;
        v8 = 0;
        while (v8 < 12) {
            if (((struct { u8 pad[100]; struct { s32 a; } e[1]; } *)v4)->e[v8].a > 0) {
                if (((struct { u8 pad[52]; struct { s32 a; } e[1]; } *)v4)->e[v8].a <= 0) {
                    FxMod150Spawn(v4, v8);
                    ((struct { u8 pad[52]; struct { s32 a; } e[1]; } *)v4)->e[v8].a = 6;
                    ((struct { u8 pad[100]; struct { s32 a; } e[1]; } *)v4)->e[v8].a--;
                }
                ((struct { u8 pad[52]; struct { s32 a; } e[1]; } *)v4)->e[v8].a--;
                vC = 0;
            }
            v8 = (v8 + 1);
        }
        if (vC) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 35:
        if (M(s32, a0, 0xc) >= 120) {
            BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 36:
        BtlUnitsSetSpeed(0, 7, 1.0f);
        M(s32, a0, 0x24) = 0;
        M(s32, a0, 0x8) = 48;
        M(s32, a0, 0xc) = 0;
        break;
    case 48:
        if (M(s32, a0, 0xc) >= 3) {
            *(s32 *)a0 = 0;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            CameraStart(1, 64, 0, 0);
            func_01500498(a0);
            return;
        }
        break;
    }
    func_01500E80(v4);
    func_015019E8(v4);
}
