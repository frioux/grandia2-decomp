#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 btlPhasePtr[];
extern s32 FxMod111Spawn(s32);

void BtlMod111After(s32 a0) {
    register f32 x, y, z;
    s32 v4;
    f32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    if (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12) {
        v4 = M(s32, a0, 0x11c);
        if (*(s32 *)v4 > 0) {
            if (M(f32, v4, 0x4) < 1.0f) {
                M(f32, v4, 0x4) = (M(f32, v4, 0x4) - 0.0625f);
                if (M(f32, v4, 0x4) <= 0.0f) {
                    *(s32 *)v4 = 0;
                }
            }
            switch (*(s32 *)v4) {
            case 1:
                M(f32, v4, 0x28) = (M(f32, v4, 0x28) + M(f32, v4, 0x8));
                if (4e+02f < M(f32, v4, 0x28)) {
                    M(f32, v4, 0x4) = 0.9375f;
                    *(s32 *)v4 = 2;
                }
            case 2:
                M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x18));
                M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x1c));
                M(f32, v4, 0x14) = (M(f32, v4, 0x14) + M(f32, v4, 0x20));
                M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) - 0.5f);
                if (!((*(s32 *)(*(s32 *)btlPhasePtr) != 128) || (M(s32, a0, 0x48) < 64))) {
                    vC = UnitPartPosition(M(s32, a0, 0x58), 1);
                    {
                        x = *(*(f32 **)&vC)++;
                        y = *(*(f32 **)&vC)++;
                        z = *(f32 *)vC;
                        vC = (v4 + 12);
                        x -= *(*(f32 **)&vC)++;
                        y -= *(*(f32 **)&vC)++;
                        z -= *(f32 *)vC;
                        v8 = x * x + y * y + z * z;
                    }
                    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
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
                        }
                    }
                }
                break;
            case 3:
                break;
            }
            FxMod111Spawn(a0);
        }
        v10 = ((M(s32, a0, 0x11c)) + 56);
        v14 = 0;
        for (; v14 < 16; v14 = (v14 + 1), v10 = (v10 + 32)) {
            if (*(s32 *)v10 <= 0) continue;
            M(f32, v10, 0x8) = (M(f32, v10, 0x8) + M(f32, v10, 0x14));
            M(f32, v10, 0xc) = (M(f32, v10, 0xc) + M(f32, v10, 0x18));
            M(f32, v10, 0x10) = (M(f32, v10, 0x10) + M(f32, v10, 0x1c));
            M(f32, v10, 0x18) = (M(f32, v10, 0x18) - 0.7f);
            if (*(s32 *)v10 == 1) {
                M(f32, v10, 0x4) = (M(f32, v10, 0x4) - 0.125f);
                if (M(f32, v10, 0x4) <= 0.0f) {
                    *(s32 *)v10 = 0;
                }
            } else {
                vC = M(s32, a0, 0x11c);
                M(f32, v10, 0x4) = (M(f32, v10, 0x4) + 0.03125f);
                if (!(*(s32 *)vC)) {
                    *(s32 *)v10 = 0;
                }
            }
        }
    }
}
