#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01620440(s32, s32);
extern s32 func_016209D0(s32);
extern s32 FxMod162Draw();
extern s32 BtlMod162CameraShot();
extern s32 func_01621570(s32, s32);
extern s32 func_016218C0(s32);

void FxMod162Update(s32 a0) {
    s32 pad4;
    s32 v8;
    v8 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v8 = 1;
        M(s32, v8, 0x118) = -1;
        M(s32, a0, 0xc) = 0;
        CameraStart(2, 128, M(s32, a0, 0x18), 0);
        M(s32, a0, 0x8)++;
    case 1:
    case 2:
        func_01620440(a0, v8);
        if (!(*(s32 *)v8 || (M(s32, v8, 0x118) != -1))) {
            M(s32, v8, 0x118) = SePlayHeld(0x645, 0);
        }
        if (M(s32, a0, 0xc) == 64) {
            CameraStart(0, 120, M(s32, a0, 0x18), BtlMod162CameraShot);
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (!((M(s32, a0, 0x8) != 2) || *(s32 *)v8)) {
            func_016218C0(v8);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, a0, 0x24) = FxMod162Draw;
        SePlayHeld(0x646, 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 4:
        func_01621570(v8, a0);
        if (M(s32, a0, 0xc) == 40) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if ((((M(s32, a0, 0xc)) + (M(s32, a0, 0xc))) == 20)) {
            SePlayHeld(0x647, 0);
        }
        if (M(s32, a0, 0xc) == M(s32, v8, 0xd8)) {
            BtlHitResolve(M(s32, a0, 0x18), M(s32, v8, 0x114), 0);
            if (M(s32, v8, 0x118) != -1) {
                sdStop(M(s32, v8, 0x118));
            }
        }
        if (M(s32, a0, 0xc) == M(s32, v8, 0x1ac)) {
            M(s32, a0, 0x8)++;
        }
        break;
    case 5:
        func_016209D0(a0);
        *(s32 *)a0 = 0;
        M(s32, a0, 0x24) = 0;
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        CameraStart(1, 64, 0, 0);
        break;
    }
}
