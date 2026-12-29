#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod16ETargetsInit(s32, s32);
extern s32 FxMod16EFree(s32, s32);
extern s32 func_016E0868(s32, s32);
extern s32 FxMod16ETargetStep(s32, s32, s32);
extern s32 FxMod16EDraw();
extern s32 BtlMod16ECameraShot();
extern s32 BtlMod16ECameraShot2();
extern s32 BtlMod16ECameraShot3();

void FxMod16EUpdate(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        FxMod16ETargetsInit(a0, v4);
        vC = (v8 + 0x108);
        *(s32 *)vC = a0;
        M(s32, vC, 0x4) = v4;
        switch (M(s32, v4, 0x96f8)) {
        case 0:
            CameraStart(0, 96, v8, BtlMod16ECameraShot);
            break;
        case 1:
            CameraStart(0, 96, v8, BtlMod16ECameraShot2);
            break;
        case 2:
            CameraStart(0, 96, v8, BtlMod16ECameraShot3);
            UnitEffectSetState(*(s32 *)v8, 5);
            break;
        }
        M(s32, v8, 0x50)++;
        M(s32, v8, 0x54) = 0;
        *(s32 *)v4 = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 1:
    case 2:
        func_016E0868(a0, v4);
        if (!(!(M(s32, a0, 0xc) < 33) || (M(s32, v4, 0x96f8) != 2))) {
            BtlUnitsSetSpeed(v8, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        }
        if (!((*(s32 *)v4 || (M(s32, a0, 0xc) < 65)) || (M(s32, a0, 0x8) != 2))) {
            M(s32, a0, 0x24) = FxMod16EDraw;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, v4, 0x4) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        vC = (v4 + 52);
        v10 = (s32)((u8 *)&((struct { u8 pad[52]; struct { u8 b[0xc8c]; } e[1]; } *)v4)->e[M(s32, v4, 0x96f4)]);
        v14 = 0;
        M(s32, v4, 0x4)++;
        while ((u32)vC < v10) {
            switch (*(s32 *)vC) {
            case 0:
                v14 = (v14 + 1);
                break;
            case 1:
                if (M(s32, vC, 0x4) > 0) {
                    M(s32, vC, 0x4)--;
                } else {
                    *(s32 *)vC = 2;
                    SePlayHeld(0x799, (vC + 12));
                    SePlayHeld(0x79a, (vC + 12));
                }
                break;
            case 2:
                FxMod16ETargetStep(M(s32, a0, 0x18), vC, 0);
                break;
            case 3:
                FxMod16ETargetStep(M(s32, a0, 0x18), vC, 1);
                break;
            }
            vC = (vC + 0xc8c);
        }
        if (v14 == M(s32, v4, 0x96f4)) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        CameraStart(1, 96, 0, 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 5:
        if (!((M(s32, v4, 0x96f8) != 2) || !(M(s32, a0, 0xc) < 33))) {
            BtlUnitsSetSpeed(v8, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        } else if (M(s32, a0, 0xc) == 64) {
            M(s32, a0, 0x24) = 0;
            FxMod16EFree(a0, v4);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    }
}
