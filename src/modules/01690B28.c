#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01690068(s32, s32);
extern s32 func_01690460(s32);
extern s32 func_01690500(s32, s32);
extern s32 func_01690FB0(s32, s32);
extern s32 func_01691CD0();
extern s32 BtlMod169CameraShot();

void FxMod169Update(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    M(s32, v4, 0x4)++;
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v4 = 1;
        CameraStart(2, 128, v8, 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_01690068(a0, v4);
        if (!(*(s32 *)v4)) {
            func_01690500(a0, v4);
            M(s32, a0, 0x24) = func_01691CD0;
            M(s32, v4, 0x4) = 0;
            (*(s32 *)v4)++;
            M(s32, v4, 0x1764) = SePlayHeld(0x673, ((((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128));
            M(s32, v4, 0x1768) = SePlayHeld(0x674, ((((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128));
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        func_01690FB0(a0, v4);
        if (M(s32, a0, 0xc) >= 65) {
            CameraStart(0, 120, (((M(s32, v4, 0x8)) * 0x254) + (*(s32 *)btlUnitsPtr)), BtlMod169CameraShot);
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
    case 4:
    case 5:
        func_01690FB0(a0, v4);
        if (M(s32, a0, 0xc) == 30) {
            M(s32, v4, 0x4) = 0;
            (*(s32 *)v4)++;
        }
        if (M(s32, a0, 0x8) == 4) {
            SePlayHeld(0x672, 0);
            M(s32, a0, 0x8)++;
        }
        break;
    case 6:
        if (M(s32, v4, 0x1764) != -1) {
            sdStop(M(s32, v4, 0x1764));
        }
        if (M(s32, v4, 0x1768) != -1) {
            sdStop(M(s32, v4, 0x1768));
        }
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 7:
        func_01690FB0(a0, v4);
        if (M(s32, a0, 0xc) == 30) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            CameraStart(1, 128, 0, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 8:
        if (M(s32, a0, 0xc) == 64) {
            M(s32, a0, 0x24) = 0;
            func_01690460(a0);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    }
}
