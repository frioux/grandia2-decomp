#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct {
    s32 w[3];
} Block12;
extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern s32 BtlMod187MovePay(s32);
extern s32 BtlMod187MoveRelease(s32);

void func_018725F8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x120);
    v8 = (s32) ((u8 *) (&((struct {
        u8 b[0x254];
    } *) (*((s32 *) btlUnitsPtr)))[M(s32, a0, 0x58)]));
    switch (M(s32, a0, 0x50)) {
        case 0:
            switch (M(s32, a0, 0x54)) {
            case 0:
                if (!BtlMod187MovePay(a0))
                return;
                vC = (s32) ((((double) atan2f(M(f32, v8, 0x80) - M(f32, a0, 0x80), M(f32, v8, 0x88) - M(f32, a0, 0x88))) * 65536.0) / 6.283184);
                if (0x7fff >= ((((s32) ((((double) atan2f(M(f32, v8, 0x80), M(f32, v8, 0x88))) * 65536.0) / 6.283184)) - vC) & 0xffff)) {
                M(s32, a0, 0x28) = M(s32, v4, 0x2c);
                M(s32, a0, 0x2c) = M(s32, v4, 0x40);
                M(s32, a0, 0x30) = (M(s32, a0, 0x34) = M(s32, v4, 0x54));
                M(f32, a0, 0x38) = (M(f32, a0, 0x40) = 0.0f);
                M(f32, a0, 0x44) = ((f32) ((u32) M(s32, M(s32, a0, 0x28), 0x4))) - 1.0f;
            } else {
                M(s32, a0, 0x28) = M(s32, v4, 0x30);
                M(s32, a0, 0x2c) = M(s32, v4, 0x44);
                M(s32, a0, 0x30) = (M(s32, a0, 0x34) = M(s32, v4, 0x58));
                M(f32, a0, 0x38) = (M(f32, a0, 0x40) = 0.0f);
                M(f32, a0, 0x44) = ((f32) ((u32) M(s32, M(s32, a0, 0x28), 0x4))) - 1.0f;
            }
                M(s32, a0, 0x54)++;
            case 1:
                v18 = njSqrt((M(f32, v8, 0x80) * M(f32, v8, 0x80)) + (M(f32, v8, 0x88) * M(f32, v8, 0x88)));
                v1C = ((f32) ((struct {
                u8 pad[252];
                struct {
                    s16 a;
                    u8 p[58];
                } e[1];
            } *) v4)->e[M(s32, a0, 0x74)].a) + M(f32, a0, 0x70);
                if (v18 < 1.0f) {
                v10 = 0;
                v14 = -v1C;
            } else {
                v10 = M(f32, v8, 0x80) - (M(f32, v8, 0x80) * (v1C / v18));
                v14 = M(f32, v8, 0x88) - (M(f32, v8, 0x88) * (v1C / v18));
            }
                BtlUnitMoveDir(a0, (s32) ((((double) atan2f(v10 - M(f32, a0, 0x80), v14 - M(f32, a0, 0x88))) * 65536.0) / 6.283184), (((f32) M(s32, a0, 0x15c)) * 9.6f) * (((*((s32 *) (*((s32 *) btlActingUnitPtr)))) == 12) ? (M(f32, a0, 0x24c)) : (0.01f)), 1);
                if (njSqrt(((v10 - M(f32, a0, 0x80)) * (v10 - M(f32, a0, 0x80))) + ((v14 - M(f32, a0, 0x88)) * (v14 - M(f32, a0, 0x88)))) <= 5e+01f) {
                M(s32, a0, 0x54)++;
            }
            case 2:
                if ((__builtin_fabsf((f32) BtlUnitTurnToTargetAt(a0, 32, 0x100)) < 4096.0f) && (M(s32, a0, 0x54) == 2)) {
                M(s32, a0, 0x54)++;
            }
                M(s32, a0, 0x6c)--;
                if (M(s32, a0, 0x6c) <= 0) {
                FxFailLabelShow(a0, ((f32) ((struct {
                    u8 pad[0x104];
                    struct {
                        s16 a;
                        u8 p[58];
                    } e[1];
                } *) v4)->e[M(s32, a0, 0x74)].a) * 0.0001f);
                BtlMod187MoveRelease(a0);
            }
                break;
            case 3:
                M(s32, a0, 0x60) = M(s32, a0, 0x60) | 1;
                M(s32, a0, 0x28) = M(s32, v4, 0x34);
                M(s32, a0, 0x2c) = M(s32, v4, 0x48);
                M(s32, a0, 0x30) = (M(s32, a0, 0x34) = M(s32, v4, 0x5c));
                M(f32, a0, 0x38) = (M(f32, a0, 0x40) = 0.0f);
                M(f32, a0, 0x44) = ((f32) ((u32) M(s32, M(s32, a0, 0x28), 0x4))) - 1.0f;
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x54)++;
            case 4:
                BtlUnitTurnToTargetAt(a0, 32, 0x100);
                if (BtlMotionEventFind(a0, 1, 0)) {
                if (BtlUnitAttackReaches(a0)) {
                    BtlHitResolve(a0, v8, (s32) ((((double) atan2f(M(f32, a0, 0x80) - M(f32, v8, 0x80), M(f32, a0, 0x88) - M(f32, v8, 0x88))) * 65536.0) / 6.283184));
                }
                M(s32, a0, 0x60) = M(s32, a0, 0x60) & 0xfffffffe;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0xc0) = 1;
                M(f32, a0, 0xc8) = ((f32) ((struct {
                    u8 pad[0x104];
                    struct {
                        s16 a;
                        u8 p[58];
                    } e[1];
                } *) v4)->e[M(s32, a0, 0x74)].a) * 0.0001f;
                M(s32, a0, 0x54) = 1;
            }
                break;
        }
            break;
        case 1:
            if ((!M(s32, a0, 0x54)) || (M(f32, a0, 0x38) == M(f32, a0, 0x40))) {
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlMod187MoveRelease(a0);
        }
            break;
    }
}
