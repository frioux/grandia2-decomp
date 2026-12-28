#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_019A91B0(s32, f32, f32);

void func_019A8C90(s32 a0) {
    register f32 x, y, z;
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    s32 v18;
    v4 = ((M(s32, a0, 0x118)) + 0x1b8);
    v8 = 0;
    for (; v8 < 128; v8 = (v8 + 1), v4 = (v4 + 36)) {
        if (*(s32 *)v4 < 0) continue;
        M(f32, v4, 0xc) = (M(f32, v4, 0xc) + (njSin(M(s32, v4, 0x1c)) * M(f32, v4, 0x20)));
        M(f32, v4, 0x14) = (M(f32, v4, 0x14) + (njCos(M(s32, v4, 0x1c)) * M(f32, v4, 0x20)));
        M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x18));
        M(f32, v4, 0x18) = (M(f32, v4, 0x18) - 2.0f);
        M(f32, v4, 0x8) = (M(f32, v4, 0x8) + 0.125f);
        M(f32, v4, 0x20) = (M(f32, v4, 0x20) * 0.97f);
        if (M(f32, v4, 0x10) < 2e+01f) {
            func_019A91B0(a0, M(f32, v4, 0xc), M(f32, v4, 0x14));
            *(s32 *)v4 = -1;
        } else {
            if (!((M(s32, v4, 0x4)) & 1)) {
                (*(s32 *)v4)++;
                if (*(s32 *)v4 >= 32) {
                    *(s32 *)v4 = 0;
                }
            }
            M(s32, v4, 0x4)++;
            vC = M(s32, a0, 0x118);
            v10 = 0;
            while (v10 < 4) {
                if (!((((struct { u8 pad[0x1a8]; struct { s32 a; } e[1]; } *)vC)->e[v10].a) & 255)) {
                    v18 = UnitPartPosition(v10, 1);
                    {
                        x = *(*(f32 **)&v18)++;
                        y = *(*(f32 **)&v18)++;
                        z = *(f32 *)v18;
                        v18 = (v4 + 12);
                        x -= *(*(f32 **)&v18)++;
                        y -= *(*(f32 **)&v18)++;
                        z -= *(f32 *)v18;
                        v14 = x * x + y * y + z * z;
                    }
                    if (v14 < 2.25e+04f) {
                        v18 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]);
                        if (!(((struct { u8 pad[0x1a8]; struct { s32 a; } e[1]; } *)vC)->e[v10].a)) {
                            UnitHitReaction(v18, ((s32)((((double)atan2f((M(f32, a0, 0x80) - M(f32, v18, 0x80)), (M(f32, a0, 0x88) - M(f32, v18, 0x88)))) * 65536.0) / 6.283184)), 5e+01f, 3);
                        } else {
                            func_0011CE28(a0, v18, ((s32)((((double)atan2f((M(f32, a0, 0x80) - M(f32, v18, 0x80)), (M(f32, a0, 0x88) - M(f32, v18, 0x88)))) * 65536.0) / 6.283184)));
                        }
                        ((struct { u8 pad[0x1a8]; struct { s32 a; } e[1]; } *)vC)->e[v10].a = 16;
                    }
                }
                v10 = (v10 + 1);
            }
        }
    }
}
