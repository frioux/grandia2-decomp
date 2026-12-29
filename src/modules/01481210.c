#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];
extern s32 func_014806B0(s32, s32);
extern s32 func_01481930(s32, s32, s32);
extern s32 func_014820E0(s32);
extern s32 BtlMod148CameraShot3();
extern s32 BtlMod148CameraShot2();
extern s32 BtlMod148CameraShot4();

void func_01481210(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    M(s32, a1, 0x2c)++;
    switch (M(s32, a1, 0x28)) {
    case 0:
        if (M(s32, a1, 0x1a30) == 184) {
            M(s32, a1, 0x28) = 1;
            M(s32, a1, 0x30) = 2;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        } else {
            M(s32, a1, 0x30) = 0;
            M(s32, a1, 0x28)++;
        }
        break;
    case 1:
        switch (M(s32, a1, 0x30)) {
        case 0:
            CameraStart(0, 0, M(s32, a0, 0x18), BtlMod148CameraShot2);
            M(s32, a1, 0x30)++;
            break;
        case 1:
            BtlUnitsSetSpeed(M(s32, a0, 0x18), 7, 0.0f);
            BtlUnitsSetSpeed(M(s32, a0, 0x18), 1, 1.0f);
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a1, 0x30)++;
            break;
        case 2:
            M(s32, a1, 0x2c) = 0;
            break;
        }
        break;
    case 2:
        if (M(s32, a1, 0x2c) == 30) {
            M(s32, a1, 0x2c) = 0;
            M(s32, a1, 0x30) = 0;
            M(s32, a1, 0x28)++;
        }
        break;
    case 3:
        switch (M(s32, a1, 0x30)) {
        case 0:
            v8 = ((*(s32 *)btlUnitsPtr) + ((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254));
            vC = (v8 + 0x108);
            *(s32 *)vC = a0;
            CameraStart(0, 0, (((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), BtlMod148CameraShot3);
            M(s32, a1, 0x30)++;
            break;
        case 1:
            BtlUnitsSetSpeed(M(s32, a0, 0x18), 7, 0.0f);
            BtlUnitsSetSpeed(M(s32, a0, 0x18), 2, 1.0f);
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a1, 0x2c) = 0;
            M(s32, a1, 0x30)++;
            break;
        case 2:
            if (M(s32, a1, 0x2c) == 90) {
                v8 = (a1 + 0x1938);
                vC = (a1 + 56);
                while (((u32)vC < v8)) {
                    func_014806B0(vC, 0);
                    *(s32 *)vC = 10;
                    vC = (vC + 100);
                }
                SePlayHeld(0x591, 0);
                M(s32, *(s32 *)btlCameraShotPtr, 0x8)++;
                M(s32, a1, 0x2c) = 0;
                M(s32, a1, 0x30)++;
            }
            break;
        case 3:
            if (M(s32, a1, 0x2c) == 90) {
                M(s32, a1, 0x38) = 20;
                SePlayHeld(0x593, 0);
                SePlayHeld(0x594, 0);
            }
            if (M(s32, a1, 0x2c) == 145) {
                SePlayHeld(0x592, 0);
                CameraStart(0, 195, (((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), BtlMod148CameraShot4);
                M(s32, a1, 0x2c) = 0;
                M(s32, a1, 0x28)++;
            }
            if (M(s32, a1, 0x2c) >= 91) {
                func_014820E0(a1);
            }
            break;
        }
        break;
    case 4:
        if (M(s32, a1, 0x34) > 0) {
            func_014820E0(a1);
        } else {
            BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
            CameraStart(1, 128, 0, 0);
            M(s32, a0, 0x8)++;
            M(s32, a1, 0x28)++;
        }
        break;
    }
    vC = (a1 + 56);
    v8 = (a1 + 0x1938);
    while (((u32)vC < v8)) {
        func_01481930(vC, a1, (((vC + 100) != v8) ? (vC + 100) : 0));
        vC = (vC + 100);
    }
}
