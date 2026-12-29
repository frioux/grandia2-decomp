#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01760058(s32, s32);
extern s32 func_01760D20(s32, s32);
extern s32 func_01760FB0(s32);
extern s32 func_01761450(s32, s32);
extern s32 func_017619A0();
extern s32 BtlMod176CameraShot();
extern s32 BtlMod176CameraShot2();
extern s32 BtlMod176CameraShot3();

void FxMod176Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        func_01760058(a0, v4);
        vC = (v8 + 0x108);
        *(s32 *)vC = a0;
        M(s32, vC, 0x4) = v4;
        switch (M(s32, v4, 0x428)) {
        case 0:
            CameraStart(0, 128, v8, BtlMod176CameraShot);
            break;
        case 1:
            CameraStart(0, 128, v8, BtlMod176CameraShot2);
            break;
        case 2:
            CameraStart(0, 128, v8, BtlMod176CameraShot3);
            break;
        }
        M(s32, v8, 0x50)++;
        M(s32, v8, 0x54) = 0;
        M(s32, v4, 0x3e8) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 1:
    case 2:
        func_01760D20(a0, v4);
        if (((M(s32, a0, 0xc) < 33) && (M(s32, v4, 0x428) == 2))) {
            BtlUnitsSetSpeed(v8, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        }
        if (!(M(s32, v4, 0x3e8)) && (M(s32, a0, 0xc) >= 65) && (M(s32, a0, 0x8) == 2)) {
            M(s32, a0, 0x24) = func_017619A0;
            M(s32, v4, 0x3ec) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        func_01761450(a0, v4);
        if (M(s32, a0, 0xc) == 40) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    case 4:
        if (((M(s32, v4, 0x428) == 2) && (M(s32, a0, 0xc) < 33))) {
            BtlUnitsSetSpeed(v8, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        } else if (M(s32, a0, 0xc) == 64) {
            M(s32, a0, 0x24) = 0;
            func_01760FB0(a0);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    }
}
