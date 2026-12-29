#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern s32 FxMod105Spawn(s32);
extern s32 BtlMod105CameraShot3();
extern s32 BtlMod105Move80Reaction();

void func_01053B50(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 0x140);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        vC = UnitPartPosition(*(s32 *)a0, 35);
        M(f32, v8, 0x8) = *(f32 *)vC;
        M(f32, v8, 0xc) = (M(f32, vC, 0x4) + 2e+01f);
        M(f32, v8, 0x10) = M(f32, vC, 0x8);
        break;
    case 2:
    case 3:
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) + (njSin(M(s32, v8, 0x14)) * M(f32, v8, 0x18)));
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + (njCos(M(s32, v8, 0x14)) * M(f32, v8, 0x18)));
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x1c));
        M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) - 1.0f);
        if (!((*(s32 *)v8 != 3) || !(M(f32, v8, 0x1c) <= 0.0f))) {
            SePlayHeld(0x375, (v8 + 8));
            CameraStart(0, 128, a0, BtlMod105CameraShot3);
            (*(s32 *)v8)++;
        }
        break;
    case 4:
        M(f32, v8, 0x20) = (M(f32, v8, 0x20) + 0.05f);
        if (1.0f <= M(f32, v8, 0x20)) {
            M(f32, v8, 0x20) = 1.0f;
            (*(s32 *)v8)++;
        }
        break;
    case 5:
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x1c));
        M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) - 1.0f);
        if (M(f32, v8, 0xc) <= (M(f32, v8, 0x20) * 6e+02f)) {
            SePlayHeld(0x376, 0);
            v10 = *(s32 *)btlUnitsPtr;
            vC = 1;
            while (((u32)vC < 0x1000)) {
                if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & vC)) {
                    BtlHitResolve(a0, v10, ((M(s32, a0, 0xa8)) + 0x8000));
                    if (!((M(s32, v10, 0x60)) & 4)) {
                        BtlUnitSetReactionHandler(v10, BtlMod105Move80Reaction);
                        if (M(s32, v10, 0x4)) {
                            v14 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v10, 0x4)]);
                            UnitHitReaction(v14, ((M(s32, v14, 0xa8)) + 0x8000), 0.0f, 0);
                            BtlUnitSetReactionHandler(v14, BtlMod105Move80Reaction);
                        }
                    }
                }
                vC = (vC << 1);
                v10 = (v10 + 0x254);
            }
            M(f32, v8, 0xc) = (M(f32, v8, 0x20) * 6e+02f);
            BtlCamShakeStart(50, 1e+02f, 0.0f, 8e+01f, 0.0f, 0);
            (*(s32 *)v8)++;
            M(s32, v8, 0x4) = 0;
        }
        break;
    case 6:
        if (M(s32, v8, 0x4) >= 33) {
            SePlayHeld(0x377, (v8 + 8));
            M(s32, v8, 0x28) = 0;
            v14 = 0;
            while (v14 < 32) {
                FxMod105Spawn(a0);
                v14 = (v14 + 1);
            }
            (*(s32 *)v8)++;
        }
        break;
    case 7:
        M(f32, v8, 0x28) = (M(f32, v8, 0x28) + 0.25f);
        if (M(f32, v8, 0x28) > (((f32)((u32)(M(s32, M(s32, v4, 0x14), 0x4)))) - 1.0f)) {
            M(f32, v8, 0x28) = (((f32)((u32)(M(s32, M(s32, v4, 0x14), 0x4)))) - 1.0f);
            (*(s32 *)v8)++;
            M(s32, v8, 0x4) = 0;
        }
        FxMod105Spawn(a0);
        break;
    case 8:
        if (M(s32, v8, 0x4) >= 129) {
            M(f32, v8, 0x24) = (M(f32, v8, 0x24) - 0.015625f);
            if (M(f32, v8, 0x24) < 0.0f) {
                M(s32, v8, 0x24) = 0;
                *(s32 *)v8 = 0;
            }
        } else {
            FxMod105Spawn(a0);
        }
        break;
    }
    M(s32, v8, 0x4)++;
}
