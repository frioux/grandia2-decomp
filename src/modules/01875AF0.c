#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern s32 BtlMod187MovePay(s32);
extern s32 BtlMod187MoveRelease(s32);
extern s32 BtlMod187MoveFinish(s32);
extern s32 func_01875828(s32);
extern s32 func_01875A28(s32);
extern s32 BtlMod187Unit4Attack2Draw();
extern s32 func_018771A0(s32);
extern s32 func_018771E8(s32);
extern s32 BtlMod187Unit4Attack2Reaction();
extern s32 BtlMod187Unit4Attack2Reaction2();
extern s32 BtlMod187CameraShot();

void func_01875AF0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    s32 v20;
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    v8 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            vC = M(s32, a0, 0x120);
            v10 = ((s32)((((double)atan2f((M(f32, v4, 0x80) - M(f32, a0, 0x80)), (M(f32, v4, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            if (0x7fff >= ((((s32)((((double)atan2f(M(f32, v4, 0x80), M(f32, v4, 0x88))) * 65536.0) / 6.283184)) - v10) & 0xffff)) {
                M(s32, a0, 0x28) = M(s32, vC, 0x2c);
                M(s32, a0, 0x2c) = M(s32, vC, 0x40);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, vC, 0x54);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            } else {
                M(s32, a0, 0x28) = M(s32, vC, 0x30);
                M(s32, a0, 0x2c) = M(s32, vC, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, vC, 0x58);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            M(s32, a0, 0x54)++;
        case 1:
            v10 = M(s32, a0, 0x120);
            v1C = njSqrt(((M(f32, v4, 0x80) * M(f32, v4, 0x80)) + (M(f32, v4, 0x88) * M(f32, v4, 0x88))));
            if (v1C < 1.0f) {
                v14 = 0;
                v18 = -8e+02f;
            } else {
                v14 = (M(f32, v4, 0x80) - (M(f32, v4, 0x80) * (8e+02f / v1C)));
                v18 = (M(f32, v4, 0x88) - (M(f32, v4, 0x88) * (8e+02f / v1C)));
            }
            BtlUnitMoveDir(a0, ((s32)((((double)atan2f((v14 - M(f32, a0, 0x80)), (v18 - M(f32, a0, 0x88)))) * 65536.0) / 6.283184)), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 3);
            if (njSqrt((((v14 - M(f32, a0, 0x80)) * (v14 - M(f32, a0, 0x80))) + ((v18 - M(f32, a0, 0x88)) * (v18 - M(f32, a0, 0x88))))) <= 5e+01f) {
                M(s32, a0, 0x54)++;
            }
        case 2:
            if (!(!(__builtin_fabsf(((f32)BtlUnitTurnToTargetAt(a0, 32, 0x100))) < 4096.0f) || (M(s32, a0, 0x54) != 2))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            M(s32, a0, 0x6c)--;
            if (M(s32, a0, 0x6c) <= 0) {
                v10 = M(s32, a0, 0x120);
                FxFailLabelShow(a0, (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v10)->e[M(s32, a0, 0x74)].a)) * 0.0001f));
                BtlMod187MoveRelease(a0);
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod187MovePay(a0))) return;
            M(s32, a0, 0x118) = BattleAlloc(44);
            v8 = M(s32, a0, 0x118);
            M(s32, v8, 0x10) = 0;
            CameraStart(0, 128, a0, BtlMod187CameraShot);
            BtlLightFadeStart(0, 1, 32, 0.25f);
            M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 16);
            vC = *(s32 *)btlUnitsPtr;
            v20 = (((s32)((((double)atan2f((M(f32, v4, 0x80) - M(f32, a0, 0x80)), (M(f32, v4, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184)) & 0xffff);
            v10 = 0;
            while (v10 < 4) {
                ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v10].a = 0;
                if (M(s32, vC, 0x48) >= 64) {
                    if (njSqrt((((M(f32, vC, 0x80) - M(f32, a0, 0x80)) * (M(f32, vC, 0x80) - M(f32, a0, 0x80))) + ((M(f32, vC, 0x88) - M(f32, a0, 0x88)) * (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) < 1e+03f) {
                        if ((((((s32)((((double)atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184)) - v20) + 0x2000) & 0xffff) < 0x4000) {
                            M(s32, vC, 0x8) = ((M(s32, vC, 0x8)) | 16);
                            ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v10].a = vC;
                        }
                    }
                }
                v10 = (v10 + 1);
                vC = (vC + 0x254);
            }
            M(s32, a0, 0x4c) = 0;
            M(s32, v8, 0x18) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            func_01875828(a0);
            if (!(M(s32, v8, 0x18))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)v8;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            func_018771A0(a0);
            M(s32, a0, 0x104) = BtlMod187Unit4Attack2Draw;
            M(s32, a0, 0x4c) = -16;
            M(s32, a0, 0x54)++;
        case 1:
            if (0.0f < M(f32, v4, 0xc)) {
                BtlUnitTurnToTargetAt(a0, 32, 0x100);
            }
            v20 = 0;
            while (v20 < 4) {
                if (((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a) {
                    v1C = njSqrt((((M(f32, ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, 0x80) - M(f32, a0, 0x80)) * (M(f32, ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, 0x80) - M(f32, a0, 0x80))) + ((M(f32, ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, 0x88) - M(f32, a0, 0x88)) * (M(f32, ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, 0x88) - M(f32, a0, 0x88)))));
                    if ((v1C * 0.08f) < ((f32)(M(s32, a0, 0x4c)))) {
                        UnitHitReaction(((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, M(s32, ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, 0xa8), 0.0f, 0);
                        BtlUnitSetReactionHandler(((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, BtlMod187Unit4Attack2Reaction);
                        ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a = 0;
                    }
                }
                v20 = (v20 + 1);
            }
            v10 = *(s32 *)btlUnitsPtr;
            v20 = 0;
            while (v20 < 4) {
                if (!(((M(s32, v10, 0x48) < 64) || !((M(s32, v10, 0x8)) & 16)) || !(0.0f < M(f32, v10, 0xc)))) break;
                v20 = (v20 + 1);
                v10 = (v10 + 0x254);
            }
            if (v20 >= 4) {
                M(s32, v8, 0x10) = 3;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            if (!((M(s32, a0, 0x4c) < 40) || !(M(f32, a0, 0x38) == M(f32, a0, 0x40)))) {
                BtlMotionSetTime(a0, (M(f32, a0, 0x44) + 0.5f));
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (BtlMotionEventFind(a0, 3, 0)) {
                v10 = *(s32 *)btlUnitsPtr;
                vC = UnitPartPosition(4, 57);
                v20 = 0;
                while (v20 < 4) {
                    if (!((M(s32, v10, 0x48) < 64) || !((M(s32, v10, 0x8)) & 16))) {
                        M(Block12, v10, 128) = *(Block12 *)vC;
                        M(f32, v10, 0xc) = 1.0f;
                        UnitHitReaction(v10, (((s32)(((f32)((M(s32, a0, 0xa8)) + 0x8000)) + (((((f32)syRand()) / 32768.0f) - 0.5f) * 16384.0f))) & 0xffff), 0.0f, 0);
                        BtlUnitSetReactionHandler(v10, BtlMod187Unit4Attack2Reaction2);
                        ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a = v10;
                    } else {
                        ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a = 0;
                    }
                    v20 = (v20 + 1);
                    v10 = (v10 + 0x254);
                }
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            v20 = 0;
            while (v20 < 4) {
                if (!(!(((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a) || !(M(f32, ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, 0x84) == 0.0f))) {
                    BtlHitResolve(a0, ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, M(s32, ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, 0xa8));
                    PtclBtlDustSpawn(128, M(f32, ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, 0x80), M(f32, ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a, 0x88), 0);
                    ((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a = 0;
                }
                v20 = (v20 + 1);
            }
            v20 = 0;
            while (v20 < 4) {
                if (((struct { u8 pad[28]; struct { s32 a; } e[1]; } *)v8)->e[v20].a) break;
                v20 = (v20 + 1);
            }
            if (v20 >= 4) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        func_018771E8(a0);
        break;
    case 3:
        CameraStart(1, 64, 0, 0);
        v20 = M(s32, a0, 0x120);
        M(s32, a0, 0x28) = M(s32, v20, 0x28);
        M(s32, a0, 0x2c) = M(s32, v20, 0x3c);
        M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v20, 0x50);
        M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
        M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        M(s32, a0, 0xc0) = 1;
        M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v20)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
        BtlMod187MoveFinish(a0);
        BtlMod187MoveRelease(a0);
        func_01875A28(a0);
        break;
    }
}
