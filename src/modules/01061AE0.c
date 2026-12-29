#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gPartyMovesPtr[];
extern u8 btlUnitsPtr[];
extern s32 FxMod106Spawn(s32);
extern s32 BtlMod106CameraShot2();
extern s32 BtlMod106CameraShot3();
extern s32 BtlMod106CameraShot4();

void func_01061AE0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    v4 = ((M(s32, a0, 0x118)) + 36);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    if (*(s32 *)v4 <= 0) return;
    switch (*(s32 *)v4) {
    case 1:
        vC = M(s32, a0, 0x120);
        v10 = UnitPartPosition(*(s32 *)a0, M(s32, vC, 0x2c));
        M(f32, v4, 0xc) = *(f32 *)v10;
        M(f32, v4, 0x10) = (M(f32, v10, 0x4) + 3e+01f);
        M(f32, v4, 0x14) = M(f32, v10, 0x8);
        if (M(s32, v4, 0x4) < 32) {
            if (M(s32, v4, 0x4) == 8) {
                M(s32, v4, 0x68) = SePlayHeld(0x380, 0);
            }
            M(f32, v4, 0x30) = (M(f32, v4, 0x30) + 0.0625f);
            M(f32, v4, 0x24) = (M(f32, v4, 0x24) + 1.5625f);
            M(f32, v4, 0x2c) = (M(f32, v4, 0x2c) + 4.0625f);
        }
        if (BtlMotionEventFind(a0, 3, 0)) {
            CameraStart(0, 64, a0, BtlMod106CameraShot2);
            M(f32, v4, 0x18) = -2.5f;
            (*(s32 *)v4)++;
            M(s32, v4, 0x34) = 0;
        }
        break;
    case 2:
        M(f32, v4, 0xc) = (M(f32, v4, 0xc) + (njSin(M(s32, v4, 0x1c)) * 15.0f));
        M(f32, v4, 0x14) = (M(f32, v4, 0x14) + (njCos(M(s32, v4, 0x1c)) * 15.0f));
        M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x18));
        if (M(f32, v4, 0x18) < 4.0f) {
            M(f32, v4, 0x18) = (M(f32, v4, 0x18) + 0.1f);
        } else {
            M(f32, v4, 0x18) = (M(f32, v4, 0x18) - 0.1f);
        }
        M(f32, v4, 0x34) = (M(f32, v4, 0x34) + 15.0f);
        vC = *(s32 *)btlUnitsPtr;
        v14 = ((f32)(M(s16, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)gPartyMovesPtr)))[M(s32, a0, 0x78)]), 0x1c)));
        v10 = 0;
        for (; v10 < 12; v10 = (v10 + 1), vC = (vC + 0x254)) {
            if (((struct { u8 pad[56]; struct { f32 a; } e[1]; } *)v4)->e[v10].a < 0.0f) continue;
            if (M(f32, v4, 0x34) >= (((struct { u8 pad[56]; struct { f32 a; } e[1]; } *)v4)->e[v10].a - v14)) {
                SePlayHeld(0x382, (vC + 128));
                BtlHitResolve(a0, vC, ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, vC, 0x80)), (M(f32, a0, 0x88) - M(f32, vC, 0x88))))) * 65536.0) / 6.283184)));
                ((struct { u8 pad[56]; struct { f32 a; } e[1]; } *)v4)->e[v10].a = -1.0f;
            }
        }
        if (9e+02f < njSqrt(((M(f32, v4, 0xc) * M(f32, v4, 0xc)) + (M(f32, v4, 0x14) * M(f32, v4, 0x14))))) {
            *(s32 *)v4 = 3;
            M(s32, v4, 0x4) = 0;
        }
        break;
    case 3:
        v10 = ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, v4, 0xc)), (M(f32, a0, 0x88) - M(f32, v4, 0x14))))) * 65536.0) / 6.283184));
        v10 = ((v10 - (M(s32, v4, 0x1c))) & 0xffff);
        if (0x7fff >= v10) {
            if (v10 < 0x200) {
                M(s32, v4, 0x1c) = (((M(s32, v4, 0x1c)) + v10) & 0xffff);
            } else {
                M(s32, v4, 0x1c) = (((M(s32, v4, 0x1c)) + 0x200) & 0xffff);
            }
        } else if (0xfe00 < v10) {
            M(s32, v4, 0x1c) = (((M(s32, v4, 0x1c)) + v10) & 0xffff);
        } else {
            M(s32, v4, 0x1c) = (((M(s32, v4, 0x1c)) + 0xfe00) & 0xffff);
        }
        M(f32, v4, 0xc) = (M(f32, v4, 0xc) + (njSin(M(s32, v4, 0x1c)) * 15.0f));
        M(f32, v4, 0x14) = (M(f32, v4, 0x14) + (njCos(M(s32, v4, 0x1c)) * 15.0f));
        if (M(s32, v4, 0x4) >= 48) {
            CameraStart(0, 0, a0, BtlMod106CameraShot3);
            *(s32 *)v4 = 4;
            M(s32, v4, 0x4) = -1;
        }
        break;
    case 4:
        v10 = M(s32, a0, 0x120);
        vC = UnitPartPosition(*(s32 *)a0, M(s32, v10, 0x2c));
        if (!(M(s32, v4, 0x4))) {
            M(f32, v4, 0xc) = (M(f32, a0, 0x80) + (njSin(((M(s32, a0, 0xa8)) + 0x800)) * 525.0f));
            M(f32, v4, 0x14) = (M(f32, a0, 0x88) + (njCos(((M(s32, a0, 0xa8)) + 0x800)) * 525.0f));
            M(f32, v4, 0x10) = M(f32, vC, 0x4);
            M(s32, v4, 0x8) = 24;
            BtlUnitsSetSpeed(0, 7, 0.0f);
            BtlUnitsSetSpeed(a0, 1, 1.0f);
        }
        M(s32, v4, 0x1c) = ((s32)((((double)(atan2f((*(f32 *)vC - M(f32, v4, 0xc)), (M(f32, vC, 0x8) - M(f32, v4, 0x14))))) * 65536.0) / 6.283184));
        M(f32, v4, 0xc) = (M(f32, v4, 0xc) + (njSin(M(s32, v4, 0x1c)) * 15.0f));
        M(f32, v4, 0x14) = (M(f32, v4, 0x14) + (njCos(M(s32, v4, 0x1c)) * 15.0f));
        if ((njSqrt((((*(f32 *)vC - M(f32, v4, 0xc)) * (*(f32 *)vC - M(f32, v4, 0xc))) + ((M(f32, vC, 0x8) - M(f32, v4, 0x14)) * (M(f32, vC, 0x8) - M(f32, v4, 0x14))))) < M(f32, v4, 0x24))) {
            sdStop(M(s32, v4, 0x68));
            SePlayHeld(0x383, (a0 + 128));
            CameraStart(0, 48, a0, BtlMod106CameraShot4);
            M(f32, a0, 0x3c) = 0.5f;
            M(s32, v4, 0x4) = 0;
            *(s32 *)v4 = 5;
        }
        break;
    case 5:
        v10 = M(s32, a0, 0x120);
        vC = UnitPartPosition(*(s32 *)a0, M(s32, v10, 0x2c));
        M(f32, v4, 0xc) = *(f32 *)vC;
        M(f32, v4, 0x10) = M(f32, vC, 0x4);
        M(f32, v4, 0x14) = M(f32, vC, 0x8);
        if (M(s32, v4, 0x4) < 16) {
            M(f32, v4, 0x30) = (M(f32, v4, 0x30) - 0.125f);
            M(f32, v4, 0x24) = (M(f32, v4, 0x24) - 3.125f);
            M(f32, v4, 0x2c) = (M(f32, v4, 0x2c) - 8.125f);
        } else {
            ModelToggleNodeHidden(M(s32, a0, 0x20), M(s32, v10, 0x2c));
            *(s32 *)v4 = 0;
        }
        break;
    }
    M(s32, v4, 0x20) = ((M(s32, v4, 0x20)) + 0x2200);
    M(s32, v4, 0x28) = ((M(s32, v4, 0x28)) + 0x2200);
    M(s32, v4, 0x4)++;
    M(s32, v4, 0x8)++;
    FxMod106Spawn(a0);
}
