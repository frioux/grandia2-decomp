#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01810330(s32, s32);
extern s32 func_01810490(s32, s32);
extern s32 func_01811FD8(s32);
extern s32 func_018123E8(s32);
extern s32 FxMod181Draw();
extern s32 BtlMod181CameraShot();

void FxMod181Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x14);
    v8 = ((*(s32 *)btlUnitsPtr) + ((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254));
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v4 = 0;
        M(s32, v4, 0x30) = 1;
        M(s32, a0, 0x24) = FxMod181Draw;
        M(s32, a0, 0xc) = 0;
        CameraStart(4, 128, M(s32, a0, 0x18), 0);
        M(s32, a0, 0x8)++;
    case 1:
        func_01811FD8(v4);
        if (M(s32, v4, 0x30) >= 5) {
            M(s32, v4, 0xcc) = 0;
            M(f32, v4, 0xd0) = M(f32, v4, 0xd4) = M(f32, v4, 0xd8) = 1.0f;
            EnvSkySetOverlay((v4 + 196), (v4 + 204));
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
    case 3:
        func_01811FD8(v4);
        if (M(s32, a0, 0xc) < 64) {
            M(f32, v4, 0xcc) = (((f32)(M(s32, a0, 0xc))) * 0.015686275f);
        } else {
            M(f32, v4, 0xcc) = 1.0f;
            if (M(s32, a0, 0xc) == 96) {
                M(s32, M(s32, a0, 0x18), 0x50)++;
                M(s32, M(s32, a0, 0x18), 0x54) = 0;
            } else if (M(s32, a0, 0xc) == 128) {
                CameraStart(0, 0x100, M(s32, a0, 0x18), BtlMod181CameraShot);
            }
        }
        if (!((M(s32, a0, 0x8) != 3) || M(s32, v4, 0x30))) {
            func_01810330((v8 + 128), v4);
            v10 = (v4 + 120);
            vC = 0;
            while (vC < 12) {
                (*(s32 *)v10)++;
                vC = (vC + 1);
                v10 = (v10 + 4);
            }
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        ModelVlistJitter(M(s32, v4, 0xb0), M(s32, v4, 0xb4), 1e+02f, 2e+01f, 1e+02f);
        ModelTreeScrollUv(M(s32, v4, 0xa8), 0, 2);
        if (M(s32, a0, 0xc) == 192) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        } else if (M(s32, a0, 0xc) >= 0x100) {
            vC = *(s32 *)btlUnitsPtr;
            v14 = (v4 + 120);
            v10 = 0;
            while (v10 < 12) {
                if (*(s32 *)v14 >= 2) {
                    if (*(s32 *)v8 == *(s32 *)vC) {
                        BtlHitResolve(M(s32, a0, 0x18), vC, ((M(s32, M(s32, a0, 0x18), 0xa8)) + 0x8000));
                    } else {
                        BtlHitResolve(M(s32, a0, 0x18), vC, ((s32)((((double)(atan2f((M(f32, v8, 0x80) - M(f32, vC, 0x80)), (M(f32, v8, 0x88) - M(f32, vC, 0x88))))) * 65536.0) / 6.283184)));
                    }
                }
                v10 = (v10 + 1);
                vC = (vC + 0x254);
                v14 = (v14 + 4);
            }
            EnvSkySetOverlay(0, 0);
            func_018123E8(v4);
            BattleFree(M(s32, a0, 0x14));
            *(s32 *)a0 = 0;
            M(s32, a0, 0x24) = 0;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            CameraStart(1, 64, 0, 0);
        }
        break;
    }
    if (!(!(*(s32 *)a0) || !(*(s32 *)v4))) {
        func_01810490(v4, v4);
    }
}
