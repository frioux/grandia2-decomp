#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01004590(s32);
extern s32 BtlMod100Move62Reaction();
extern s32 BtlMod100Move62Reaction2();
extern s32 BtlMod100CameraShot5();
extern s32 BtlMod100CameraShot6();
extern s32 BtlMod100CameraShot7();

void func_01003618(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 0x12c);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    if (*(s32 *)v8 <= 0) return;
    if (!((!(M(s32, vC, 0x4)) || ((M(s32, vC, 0x64)) & 2)) || ((M(s32, vC, 0x60)) & 4))) {
        vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, vC, 0x4)]);
    }
    switch (*(s32 *)v8) {
    case 1:
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) + (njSin(M(s32, v8, 0x1c)) * M(f32, v8, 0x14)));
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + (njCos(M(s32, v8, 0x1c)) * M(f32, v8, 0x14)));
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
        M(f32, v8, 0x18) = (M(f32, v8, 0x18) + 0.5f);
        if ((((double)(M(f32, v8, 0x18))) > 0.0)) {
            M(s32, v8, 0x18) = 0;
        }
        break;
    case 2:
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) + (njSin(M(s32, v8, 0x1c)) * M(f32, v8, 0x14)));
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + (njCos(M(s32, v8, 0x1c)) * M(f32, v8, 0x14)));
        CameraStart(0, 0, a0, BtlMod100CameraShot5);
        (*(s32 *)v8)++;
        break;
    case 3:
        BtlUnitsSetSpeed(0, 7, 0.0f);
        BtlUnitsSetSpeed(a0, 2, 1.0f);
        v10 = M(s32, vC, 0x120);
        M(s32, vC, 0x28) = M(s32, v10, 0x28);
        M(s32, vC, 0x2c) = M(s32, v10, 0x3c);
        M(s32, vC, 0x30) = M(s32, vC, 0x34) = M(s32, v10, 0x50);
        M(f32, vC, 0x38) = M(f32, vC, 0x40) = 0.0f;
        M(f32, vC, 0x44) = (((f32)((u32)(M(s32, M(s32, vC, 0x28), 0x4)))) - 1.0f);
        M(f32, v8, 0x8) = (M(f32, vC, 0x80) + (njSin(((M(s32, a0, 0xa8)) + 0x9000)) * 6.8e+02f));
        M(f32, v8, 0x10) = (M(f32, vC, 0x88) + (njCos(((M(s32, a0, 0xa8)) + 0x9000)) * 6.8e+02f));
        M(s32, v8, 0x1c) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, v8, 0x8)), (M(f32, vC, 0x88) - M(f32, v8, 0x10))))) * 65536.0) / 6.283184));
        M(f32, v8, 0xc) = (BtlUnitTop(*(s32 *)vC) + 7e+01f);
        M(f32, v8, 0x18) = -1e+01f;
        M(f32, v8, 0x14) = 2e+01f;
        (*(s32 *)v8)++;
    case 4:
    case 5:
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) + (njSin(M(s32, v8, 0x1c)) * M(f32, v8, 0x14)));
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + (njCos(M(s32, v8, 0x1c)) * M(f32, v8, 0x14)));
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
        if (*(s32 *)v8 == 4) {
            M(f32, v8, 0x18) = (M(f32, v8, 0x18) + 0.5f);
            if (0.0f <= M(f32, v8, 0x18)) {
                M(f32, v8, 0x18) = (M(f32, v8, 0x18) + 0.5f);
                M(f32, v8, 0x14) = (M(f32, v8, 0x14) - 1.0f);
                if (1e+01f <= M(f32, v8, 0x18)) {
                    M(s32, v8, 0x20) = M(s32, v4, 0x128);
                    M(s32, v8, 0x24) = 0;
                    M(f32, v8, 0x18) = 2.0f;
                    (*(s32 *)v8)++;
                }
            }
        } else {
            M(f32, v8, 0x18) = (M(f32, v8, 0x18) - 1.0f);
            if (M(f32, v8, 0x18) < -1e+01f) {
                func_01004590(a0);
                UnitHitReaction((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), (((M(s32, v8, 0x1c)) + 0x8000) & 0xffff), 0.0f, 2);
                M(s32, v8, 0x20) = M(s32, v4, 0x124);
                M(s32, v8, 0x24) = 0;
                if ((((M(s32, vC, 0x64)) & 2) || ((M(s32, vC, 0x60)) & 4))) {
                    *(s32 *)v8 = 20;
                } else {
                    if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x4)) {
                        UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 0);
                    }
                    BtlUnitSetReactionHandler(vC, BtlMod100Move62Reaction);
                    M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) | 2);
                    *(s32 *)v8 = 10;
                    M(f32, v8, 0x18) = 1.0f;
                }
                CameraStart(0, 128, a0, BtlMod100CameraShot6);
            }
        }
        break;
    case 10:
        if (1e+01f <= M(f32, v8, 0x24)) {
            M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
            M(f32, vC, 0x84) = (M(f32, vC, 0x84) + M(f32, v8, 0x18));
            if (5e+01f <= M(f32, v8, 0x24)) {
                SePlayHeld(0x203, 0);
                M(s32, v8, 0x4) = 0;
                (*(s32 *)v8)++;
            }
        }
        break;
    case 11:
        if (M(f32, v8, 0x18) < 2e+01f) {
            M(f32, v8, 0x18) = (M(f32, v8, 0x18) + 1.0f);
        }
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
        M(f32, vC, 0x84) = (M(f32, vC, 0x84) + M(f32, v8, 0x18));
        if (M(s32, v8, 0x4) >= 48) {
            CameraStart(0, 0, a0, BtlMod100CameraShot7);
            (*(s32 *)v8)++;
        }
        break;
    case 12:
        M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((-(M(f32, a0, 0x80))), (-(M(f32, a0, 0x88)))))) * 65536.0) / 6.283184));
        M(s32, v8, 0x1c) = M(s32, a0, 0xa8);
        M(s32, vC, 0xa8) = (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff);
        M(f32, v8, 0x8) = (M(f32, a0, 0x80) + (njSin(M(s32, a0, 0xa8)) * (M(f32, a0, 0x70) + M(f32, vC, 0x70))));
        M(f32, v8, 0x10) = (M(f32, a0, 0x88) + (njCos(M(s32, a0, 0xa8)) * (M(f32, a0, 0x70) + M(f32, vC, 0x70))));
        M(f32, vC, 0x80) = M(f32, v8, 0x8);
        M(f32, vC, 0x88) = M(f32, v8, 0x10);
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) - M(f32, vC, 0x84));
        M(f32, vC, 0x84) = (((M(f32, UnitPartPosition(*(s32 *)vC, 1), 0x4) - M(f32, vC, 0x84)) * 2.0f) + 2e+03f);
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, vC, 0x84));
        M(s32, v8, 0x4) = 0;
        (*(s32 *)v8)++;
    case 13:
        if (M(s32, v8, 0x4) >= 60) {
            (*(s32 *)v8)++;
        }
    case 14:
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + 2e+01f);
        M(f32, vC, 0x84) = (M(f32, vC, 0x84) + 2e+01f);
        if (M(s32, v8, 0x4) >= 150) {
            M(s32, v4, 0x154) = 3;
            BtlUnitSetReactionHandler(vC, BtlMod100Move62Reaction2);
            SePlayHeld(0x204, 0);
            M(s32, v8, 0x20) = M(s32, v4, 0x120);
            M(s32, v8, 0x24) = 0;
            M(s32, v8, 0x14) = 0;
            M(s32, v8, 0x4) = 0;
            (*(s32 *)v8)++;
        }
        break;
    case 15:
        if (M(f32, v8, 0x14) < 2e+01f) {
            M(f32, v8, 0x14) = (M(f32, v8, 0x14) + 1.0f);
            M(s32, v8, 0x1c) = ((M(s32, v8, 0x1c)) - 0x400);
        } else {
            M(s32, v8, 0x1c) = ((M(s32, v8, 0x1c)) - 0x100);
        }
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) + (njSin(M(s32, v8, 0x1c)) * M(f32, v8, 0x14)));
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + (njCos(M(s32, v8, 0x1c)) * M(f32, v8, 0x14)));
        if (M(s32, v8, 0x4) >= 129) {
            *(s32 *)v8 = 0;
        } else if (M(s32, v8, 0x4) == 36) {
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
        }
        break;
    case 20:
        if (7e+01f <= M(f32, v8, 0x24)) {
            M(s32, v4, 0x154) = 3;
            M(s32, v8, 0x18) = 0;
            M(s32, v8, 0x4) = 0;
            (*(s32 *)v8)++;
        }
        break;
    case 21:
        if (M(f32, v8, 0x18) < 2e+01f) {
            M(f32, v8, 0x18) = (M(f32, v8, 0x18) + 1.0f);
        }
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
        if (M(s32, v8, 0x4) >= 48) {
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
            M(s32, a0, 0x50) = 10;
            *(s32 *)v8 = 0;
        }
        break;
    }
    M(f32, v8, 0x24) = (M(f32, v8, 0x24) + 0.5f);
    if (M(f32, v8, 0x24) > (((f32)((u32)(M(s32, M(s32, v8, 0x20), 0x4)))) - 1.0f)) {
        M(s32, v8, 0x24) = 0;
    }
    M(s32, v8, 0x4)++;
}
