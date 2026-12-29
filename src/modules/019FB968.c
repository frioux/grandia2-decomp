#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 FxMod19FSpawn(s32);
extern s32 BtlMod19FCameraShot9();
extern s32 BtlMod19FCameraShot10();

void func_019FB968(s32 a0) {
    register f32 x, y, z;
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    s32 v18;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 92);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        M(f32, v8, 0x14) = (M(f32, v8, 0x14) - 1.0f);
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x14));
        if (M(f32, v8, 0xc) <= 1.5e+02f) {
            M(f32, v8, 0xc) = 1.5e+02f;
            M(s32, v8, 0x20) = 1;
            CameraStart(0, 48, a0, BtlMod19FCameraShot9);
            BtlCamShakeStart(20, 3e+01f, 3.0f, 3e+01f, 3.0f, 0);
            (*(s32 *)v8)++;
        }
        break;
    case 2:
        if (7e+02f < njSqrt((((M(f32, v8, 0x8) - M(f32, a0, 0x80)) * (M(f32, v8, 0x8) - M(f32, a0, 0x80))) + ((M(f32, v8, 0x10) - M(f32, a0, 0x88)) * (M(f32, v8, 0x10) - M(f32, a0, 0x88)))))) {
            (*(s32 *)v8)++;
            M(s32, v8, 0x4) = 0;
        }
        break;
    case 3:
        M(s32, v8, 0x18) = ((M(s32, v8, 0x18)) - 0x186);
        if (M(s32, v8, 0x4) >= 40) {
            (*(s32 *)v8)++;
            M(s32, v8, 0x4) = 0;
        }
        break;
    case 4:
        if (M(s32, v8, 0x4) == 95) {
            CameraStart(0, 0, a0, BtlMod19FCameraShot10);
            BtlCamShakeStart(0, 3.0f, 0.0f, 3.0f, 0.0f, 0);
        } else if (M(s32, v8, 0x4) >= 96) {
            *(s32 *)v8 = 0;
        }
        break;
    }
    M(f32, v8, 0x8) = (M(f32, v8, 0x8) + (njSin(M(s32, v8, 0x18)) * 15.0f));
    M(f32, v8, 0x10) = (M(f32, v8, 0x10) + (njCos(M(s32, v8, 0x18)) * 15.0f));
    vC = M(s32, a0, 0x118);
    v10 = 0;
    while (v10 < 4) {
        if (((struct { u8 pad[76]; struct { s32 a; } e[1]; } *)vC)->e[v10].a == 1) {
            v18 = UnitPartPosition(v10, 1);
            {
                x = *(*(f32 **)&v18)++;
                y = *(*(f32 **)&v18)++;
                z = *(f32 *)v18;
                v18 = (v8 + 8);
                x -= *(*(f32 **)&v18)++;
                y -= *(*(f32 **)&v18)++;
                z -= *(f32 *)v18;
                v14 = x * x + y * y + z * z;
            }
            if (v14 < 6.25e+04f) {
                v18 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]);
                BtlHitResolve(a0, v18, (((M(s32, v8, 0x18)) + 0x8000) & 0xffff));
                ((struct { u8 pad[76]; struct { s32 a; } e[1]; } *)vC)->e[v10].a = 0;
            }
        }
        v10 = (v10 + 1);
    }
    M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) + 0.5f);
    if (M(f32, v8, 0x1c) >= (((f32)((u32)(M(s32, M(s32, v4, 0x28), 0x4)))) - 1.0f)) {
        M(s32, v8, 0x1c) = 0;
    } else if (!(!(M(s32, v8, 0x20)) || !((M(f32, v8, 0x1c) == 2.0f) || (M(f32, v8, 0x1c) == 8.0f)))) {
        FxMod19FSpawn(a0);
    }
    M(s32, v8, 0x4)++;
}
