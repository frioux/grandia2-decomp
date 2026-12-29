#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 btlPhasePtr[];

void BtlMod182MotionPost(s32 a0) {
    register f32 x, y, z;
    s32 v4;
    s32 v8;
    f32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    if (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12) {
        v4 = M(s32, a0, 0x11c);
        v8 = 0;
        for (; v8 < 4; v8 = (v8 + 1), v4 = (v4 + 68)) {
            if (*(s32 *)v4 > 0) {
                if (M(f32, v4, 0x4) < 1.0f) {
                    M(f32, v4, 0x4) = (M(f32, v4, 0x4) - 0.0625f);
                    if (M(f32, v4, 0x4) <= 0.0f) {
                        PointTrailFree(M(s32, v4, 0x3c));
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
                        v10 = UnitPartPosition(M(s32, a0, 0x58), 1);
                        {
                            x = *(*(f32 **)&v10)++;
                            y = *(*(f32 **)&v10)++;
                            z = *(f32 *)v10;
                            v10 = (v4 + 12);
                            x -= *(*(f32 **)&v10)++;
                            y -= *(*(f32 **)&v10)++;
                            z -= *(f32 *)v10;
                            vC = x * x + y * y + z * z;
                        }
                        v10 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
                        if ((M(f32, v10, 0x70) * M(f32, v10, 0x70)) > vC) {
                            v14 = M(s32, a0, 0x48);
                            v18 = M(s32, a0, 0x74);
                            M(s32, a0, 0x48) = M(s32, v4, 0x34);
                            M(s32, a0, 0x74) = M(s32, v4, 0x38);
                            if (M(s32, v4, 0x40)) {
                                M(s32, v10, 0x60) = ((M(s32, v10, 0x60)) | 1);
                            }
                            BtlHitResolve(a0, v10, (((M(s32, v4, 0x24)) + 0x8000) & 0xffff));
                            M(s32, a0, 0x48) = v14;
                            M(s32, a0, 0x74) = v18;
                            if (1.0f <= M(f32, v4, 0x4)) {
                                M(f32, v4, 0x4) = 0.9375f;
                            }
                            *(s32 *)v4 = 3;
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
