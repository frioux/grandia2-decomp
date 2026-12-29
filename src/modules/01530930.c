#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_015300A8(s32, s32);
extern s32 func_01530598(s32);
extern s32 func_01530698(s32, s32);
extern s32 func_01530E50(s32, s32);
extern s32 func_01531CB8();
extern s32 BtlMod153CameraShot3();
extern s32 BtlMod153CameraShot();
extern s32 BtlMod153CameraShot2();

void FxMod153Update(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v4, 0x38) = 1;
        switch (M(s32, v4, 0xac)) {
        case 143:
            CameraStart(0, 96, v8, BtlMod153CameraShot);
            break;
        default:
            CameraStart(0, 96, v8, BtlMod153CameraShot2);
            break;
        }
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_015300A8(a0, v4);
        if (!(M(s32, v4, 0x38))) {
            func_01530698(a0, v4);
            M(s32, a0, 0x24) = func_01531CB8;
            UnitEffectSetState(*(s32 *)v8, 5);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        func_01530E50(a0, v4);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 1, 1.0f);
        }
        if (M(s32, a0, 0xc) == 128) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    case 3:
        M(f32, (((M(s32, v8, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x108) = M(f32, v4, 0x9c);
        CameraStart(0, 120, (((M(s32, v8, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), BtlMod153CameraShot3);
        M(s32, v4, 0x3c) = 0;
        M(s32, v4, 0x38)++;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 4:
        if (M(s32, a0, 0xc) < 33) {
            vC = (((f32)(M(s32, a0, 0xc))) / 32.0f);
            BtlUnitsSetSpeed(v8, 1, (1.0f - vC));
            BtlUnitsSetSpeed(v8, 2, vC);
        }
        func_01530E50(a0, v4);
        break;
    case 5:
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 6:
        func_01530E50(a0, v4);
        if (M(s32, a0, 0xc) == 3) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            CameraStart(1, 128, 0, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 7:
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) == 64) {
            M(s32, a0, 0x24) = 0;
            func_01530598(a0);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    }
}
