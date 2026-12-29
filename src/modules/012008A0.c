#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 btlPhasePtr[];

void BtlMod120After(s32 a0) {
    s32 v4;
    f32 v8;
    f32 *vC;
    s32 v10;
    s32 v14;
    if (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12) {
        v4 = M(s32, a0, 0x11c);
        if (*(s32 *)v4 > 0) {
            if (M(f32, v4, 0x4) < 1.0f) {
                M(f32, v4, 0x4) = (M(f32, v4, 0x4) - 0.0625f);
                if (M(f32, v4, 0x4) <= 0.0f) {
                    PointTrailFree(M(s32, v4, 0x38));
                    *(s32 *)v4 = 0;
                }
            }
            switch (*(s32 *)v4) {
            case 1:
                M(f32, v4, 0x28) = (M(f32, v4, 0x28) + M(f32, v4, 0x8));
                if (5e+02f < M(f32, v4, 0x28)) {
                    M(f32, v4, 0x4) = 0.9375f;
                    *(s32 *)v4 = 2;
                }
            case 2:
            case 3:
                M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x18));
                M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x1c));
                M(f32, v4, 0x14) = (M(f32, v4, 0x14) + M(f32, v4, 0x20));
                M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) - 1.0f);
                if (M(f32, v4, 0x10) <= 1e+01f) {
                    if (1.0f <= M(f32, v4, 0x4)) {
                        M(f32, v4, 0x4) = 0.9375f;
                    }
                    *(s32 *)v4 = 3;
                    M(f32, v4, 0x18) = (M(f32, v4, 0x18) * 0.5f);
                    M(f32, v4, 0x20) = (M(f32, v4, 0x20) * 0.5f);
                    M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) * -0.3f);
                    M(f32, v4, 0x10) = (2e+01f - M(f32, v4, 0x10));
                }
                if (*(s32 *)v4 == 3) break;
                if (!((*(s32 *)(*(s32 *)btlPhasePtr) != 128) || (M(s32, a0, 0x48) < 64))) {
                    {
                        register f32 x, y, z;
                        vC = (f32 *)UnitPartPosition(M(s32, a0, 0x58), 1);
                        x = *vC++;
                        y = *vC++;
                        z = *(f32 *)vC;
                        vC = (f32 *)(v4 + 12);
                        x -= *vC++;
                        y -= *vC++;
                        z -= *(f32 *)vC;
                        v8 = x * x + y * y + z * z;
                    }
                    vC = (f32 *)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
                    if ((M(f32, vC, 0x70) * M(f32, vC, 0x70)) > v8) {
                        v10 = M(s32, a0, 0x48);
                        v14 = M(s32, a0, 0x74);
                        M(s32, a0, 0x48) = M(s32, v4, 0x30);
                        M(s32, a0, 0x74) = M(s32, v4, 0x34);
                        BtlHitResolve(a0, vC, (((M(s32, v4, 0x24)) + 0x8000) & 0xffff));
                        M(s32, a0, 0x48) = v10;
                        M(s32, a0, 0x74) = v14;
                        if (M(s32, vC, 0x48) != 68) {
                            if (1.0f <= M(f32, v4, 0x4)) {
                                M(f32, v4, 0x4) = 0.9375f;
                            }
                            *(s32 *)v4 = 3;
                            M(f32, v4, 0x18) = (M(f32, v4, 0x18) * -0.5f);
                            M(f32, v4, 0x20) = (M(f32, v4, 0x20) * -0.5f);
                        }
                    }
                }
                break;
            }
        }
    }
}
