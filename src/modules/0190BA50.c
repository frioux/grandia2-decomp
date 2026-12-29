#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern s32 BtlMod190MovePay(s32);
extern s32 BtlMod190MoveRelease(s32);
extern s32 BtlMod190MoveFinish(s32);
extern s32 func_0190B760(s32);
extern s32 func_0190B988(s32);
extern s32 BtlMod190Unit5Attack1Draw();
extern s32 func_0190CB50(s32);
extern s32 func_0190CE10(s32);
extern s32 BtlMod190CameraShot5();

void func_0190BA50(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[*(s32 *)(M(s32, a0, 0x11c))]);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x58)]);
    vC = M(s32, a0, 0x118);
    M(Block12, v4, 140) = M(Block12, v4, 128);
    M(Block12, v4, 128) = M(Block12, a0, 128);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod190MovePay(a0))) {
                M(Block12, v4, 128) = M(Block12, v4, 140);
                return;
            }
            CameraStart(0, 64, v4, BtlMod190CameraShot5);
            M(s32, a0, 0x118) = BattleAlloc(0x530);
            vC = M(s32, a0, 0x118);
            BtlLightFadeStart(0, 1, 32, 0.25f);
            v10 = 0;
            while (v10 < 12) {
                ((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)vC)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            v10 = 0;
            while (v10 < 4) {
                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x48) >= 64) {
                    M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x8)) | 16);
                    ((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)vC)->e[v10].a = 1;
                }
                v10 = (v10 + 1);
            }
            M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 16);
            if (*(s32 *)v4 == 5) {
                M(s32, vC, 0x44) = 0xffc0d0f0;
                M(s32, vC, 0x48) = 0x4050f0;
            } else {
                M(s32, vC, 0x44) = 0xfff0b0d0;
                M(s32, vC, 0x48) = 0xf06080;
            }
            v10 = (vC + 76);
            v14 = 0;
            while (v14 < 24) {
                M(s32, v10, 0xc) = 0;
                v14 = (v14 + 1);
                v10 = (v10 + 52);
            }
            M(s32, vC, 0x52c) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTargetAt(v4, 32, 0x100);
            M(s32, a0, 0xa8) = M(s32, v4, 0xa8);
            func_0190B760(a0);
            if (!(M(s32, vC, 0x52c))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                if (5e+02f <= njSqrt((((M(f32, a0, 0x80) - M(f32, v8, 0x80)) * (M(f32, a0, 0x80) - M(f32, v8, 0x80))) + ((M(f32, a0, 0x88) - M(f32, v8, 0x88)) * (M(f32, a0, 0x88) - M(f32, v8, 0x88)))))) {
                    M(s32, a0, 0x50) = 2;
                }
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            v14 = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, v14, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v14, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v14, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTargetAt(a0, 32, 0x100);
            BtlUnitMoveDir(a0, ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88))))) * 65536.0) / 6.283184)), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 0);
            if (5e+02f <= njSqrt((((M(f32, a0, 0x80) - M(f32, v8, 0x80)) * (M(f32, a0, 0x80) - M(f32, v8, 0x80))) + ((M(f32, a0, 0x88) - M(f32, v8, 0x88)) * (M(f32, a0, 0x88) - M(f32, v8, 0x88)))))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = M(s32, v4, 0xa8) = ((s32)((((double)(atan2f((M(f32, v8, 0x80) - M(f32, a0, 0x80)), (M(f32, v8, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = *(s32 *)vC;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, vC, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, vC, 0x10) = 0;
                func_0190CB50(a0);
                func_0190CB50(a0);
                M(s32, a0, 0x104) = BtlMod190Unit5Attack1Draw;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            func_0190CB50(a0);
            func_0190CB50(a0);
            if (M(s32, vC, 0x10) >= 24) {
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) >= 96) {
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x104) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            v14 = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, v14, 0x28);
            M(s32, a0, 0x2c) = M(s32, v14, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v14, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            v14 = M(s32, v4, 0x120);
            M(s32, v4, 0xc0) = 1;
            M(f32, v4, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v14)->e[M(s32, v4, 0x74)].a)) * 0.0001f);
            BtlMod190MoveFinish(a0);
            BtlMod190MoveRelease(a0);
            func_0190B988(a0);
            M(Block12, v4, 128) = M(Block12, v4, 140);
            return;
        }
        break;
    }
    func_0190CE10(a0);
    M(Block12, v4, 128) = M(Block12, v4, 140);
}
