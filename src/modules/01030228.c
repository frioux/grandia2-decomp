#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlChrParamsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 btlUnitSpAttackBonusPtr[];
extern u8 btlChar3GaugePtr[];
extern u8 btlPhasePtr[];

void BtlMod103After(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    f32 *v10;
    s32 v14;
    s32 v18;
    if (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12) {
        v4 = ((M(s32, a0, 0x11c)) + 0x220);
        v8 = 0;
        for (; v8 < 4; v8 = (v8 + 1), v4 = (v4 + 64)) {
            if (*(s32 *)v4 > 0) {
                if (M(f32, v4, 0x4) < 1.0f) {
                    M(f32, v4, 0x4) = (M(f32, v4, 0x4) - 0.0625f);
                    if (M(f32, v4, 0x4) <= 0.0f) {
                        PointTrailFree(M(s32, v4, 0x38));
                        if (*(s32 *)v4 < 3) {
                            *(f32 *)(*(s32 *)btlChar3GaugePtr) = (*(f32 *)(*(s32 *)btlChar3GaugePtr) + (((((f32)syRand()) / 32768.0f) * 5.0f) + 5.0f));
                            if (1e+02f <= *(f32 *)(*(s32 *)btlChar3GaugePtr)) {
                                M(f32, *(s32 *)btlChar3GaugePtr, 0x4) = 0.2f;
                            }
                        }
                        *(s32 *)v4 = 0;
                        continue;
                    }
                }
                switch (*(s32 *)v4) {
                case 1:
                    M(f32, v4, 0x2c) = (M(f32, v4, 0x2c) + M(f32, v4, 0x8));
                    if (5e+02f < M(f32, v4, 0x2c)) {
                        M(f32, v4, 0x4) = 0.9375f;
                        *(s32 *)v4 = 2;
                    }
                case 2:
                    M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x18));
                    M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x1c));
                    M(f32, v4, 0x14) = (M(f32, v4, 0x14) + M(f32, v4, 0x20));
                    if (!((*(s32 *)(*(s32 *)btlPhasePtr) != 128) || (M(s32, a0, 0x48) < 64))) {
                        {
                            register f32 x, y, z;
                            v10 = (f32 *)UnitPartPosition(M(s32, a0, 0x58), 1);
                            x = *v10++;
                            y = *v10++;
                            z = *(f32 *)v10;
                            v10 = (f32 *)(v4 + 12);
                            x -= *v10++;
                            y -= *v10++;
                            z -= *(f32 *)v10;
                            vC = x * x + y * y + z * z;
                        }
                        v10 = (f32 *)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
                        if ((M(f32, v10, 0x70) * M(f32, v10, 0x70)) > vC) {
                            v14 = M(s32, a0, 0x48);
                            M(s32, a0, 0x48) = M(s32, v4, 0x34);
                            if (M(s32, v4, 0x3c)) {
                                M(s32, v10, 0x60) = ((M(s32, v10, 0x60)) | 1);
                            }
                            BtlHitResolve(a0, v10, (((M(s32, v4, 0x24)) + 0x8000) & 0xffff));
                            if (M(s32, v10, 0x48) != 68) {
                                v18 = ((*(s32 *)(*(s32 *)btlChrParamsPtr)) + 0xffffffb0 + ((*(s32 *)(M(s32, a0, 0x120))) * 80));
                                M(s32, a0, 0x144) = ((M(s32, a0, 0x144)) + (M(s32, a0, 0x48) == 133 ? (M(u8, v18, 0x2a)) : ((M(u8, v18, 0x2b)) + (*(s32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)btlUnitSpAttackBonusPtr))[*(s32 *)a0])))));
                                if (M(s32, a0, 0x144) < 0) {
                                    M(s32, a0, 0x144) = 0;
                                } else if (M(s32, a0, 0x144) > M(s32, a0, 0x140)) {
                                    M(s32, a0, 0x144) = M(s32, a0, 0x140);
                                }
                                if (1.0f <= M(f32, v4, 0x4)) {
                                    M(f32, v4, 0x4) = 0.9375f;
                                }
                                *(s32 *)v4 = 3;
                            }
                            M(s32, a0, 0x48) = v14;
                        }
                    }
                    break;
                case 3:
                    break;
                }
            }
        }
    }
}
