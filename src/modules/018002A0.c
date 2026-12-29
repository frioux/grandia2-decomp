#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01800058(s32, s32);
extern s32 func_01800228(s32);
extern s32 func_018007D0();
extern s32 BtlMod180CameraShot();

void func_018002A0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    s32 v14;
    v8 = M(s32, a0, 0x14);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v8 = 1;
        M(s32, v8, 0x4) = 0;
        M(s32, a0, 0x24) = func_018007D0;
        M(s32, a0, 0xc) = 0;
        CameraStart(4, 128, M(s32, a0, 0x18), 0);
        M(s32, a0, 0x8)++;
    case 1:
    case 2:
        func_01800058(a0, v8);
        if (M(s32, a0, 0xc) == 96) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        } else if (M(s32, a0, 0xc) == 128) {
            CameraStart(0, 0x100, M(s32, a0, 0x18), BtlMod180CameraShot);
        }
        if (!((M(s32, a0, 0x8) != 2) || *(s32 *)v8)) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        v10 = (((f32)syRand()) / 32768.0f);
        M(s32, M(s32, v8, 0x8), 0x18) = ((M(s32, M(s32, v8, 0x8), 0x18)) + ((s32)(v10 * 65536.0f)));
        ModelTreeScrollUv(M(s32, v8, 0x8), ((s16)(v10 * 256.0f)), 2);
        if (M(s32, a0, 0xc) < 32) {
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.05f);
            if (1.0f <= M(f32, v8, 0x4)) {
                M(f32, v8, 0x4) = 1.0f;
            }
        } else if (M(s32, a0, 0xc) < 224) {
            if (M(s32, a0, 0xc) == 192) {
                M(s32, M(s32, a0, 0x18), 0x50)++;
                M(s32, M(s32, a0, 0x18), 0x54) = 0;
            }
        } else if (M(s32, a0, 0xc) < 0x100) {
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) - 0.05f);
            if (M(f32, v8, 0x4) < 0.0f) {
                M(s32, v8, 0x4) = 0;
            }
        } else {
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        func_01800228(v8);
        BattleFree(M(s32, a0, 0x14));
        *(s32 *)a0 = 0;
        M(s32, a0, 0x24) = 0;
        v14 = ((*(s32 *)btlUnitsPtr) + (*(s32 *)(M(s32, a0, 0x18)) < 4 ? 0x950 : 0));
        v4 = (*(s32 *)(M(s32, a0, 0x18)) < 4 ? 8 : 4);
        while (v4 > 0) {
            if (M(s32, v14, 0x48) >= 64) {
                BtlHitResolve(M(s32, a0, 0x18), v14, M(s32, v14, 0xa8));
            }
            v4 = (v4 - 1);
            v14 = (v14 + 0x254);
        }
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        CameraStart(1, 64, 0, 0);
        break;
    }
}
