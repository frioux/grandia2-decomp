#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01700058(s32, s32);
extern s32 func_01700618(s32, s32);
extern s32 func_017008A8(s32);
extern s32 func_01700D30(s32, s32);
extern s32 FxMod170Draw();
extern s32 BtlMod170CameraShot();
extern s32 BtlMod170CameraShot3();
extern s32 BtlMod170CameraShot2();

void FxMod170Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        func_01700058(a0, v4);
        vC = (v8 + 0x108);
        *(s32 *)vC = a0;
        M(s32, vC, 0x4) = v4;
        switch (M(s32, v4, 0x164)) {
        case 0:
            CameraStart(0, 96, v8, BtlMod170CameraShot);
            break;
        case 1:
            CameraStart(0, 96, v8, BtlMod170CameraShot3);
            break;
        case 2:
            CameraStart(0, 96, v8, BtlMod170CameraShot2);
            break;
        }
        M(s32, v8, 0x50)++;
        M(s32, v8, 0x54) = 0;
        M(s32, v4, 0x128) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 1:
    case 2:
        func_01700618(a0, v4);
        if (((M(s32, a0, 0xc) < 33) && (M(s32, v4, 0x164) == 2))) {
            BtlUnitsSetSpeed(v8, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        }
        if (!(M(s32, v4, 0x128)) && (M(s32, a0, 0xc) >= 65) && (M(s32, a0, 0x8) == 2)) {
            M(s32, a0, 0x24) = FxMod170Draw;
            M(s32, v4, 0x12c) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        func_01700D30(a0, v4);
        if (M(s32, a0, 0xc) == 40) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    case 4:
        if (((M(s32, v4, 0x164) == 2) && (M(s32, a0, 0xc) < 33))) {
            BtlUnitsSetSpeed(v8, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        } else if (M(s32, a0, 0xc) == 64) {
            M(s32, a0, 0x24) = 0;
            func_017008A8(a0);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    }
}
