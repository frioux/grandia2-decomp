#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern s32 func_013520A8(s32);

void func_01351820(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    v4 = M(s32, a0, 0x118);
    M(f32, v4, 0x3c) = (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x80) - (njSin(M(s32, a0, 0xa8)) * 1e+01f));
    M(f32, v4, 0x40) = (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x88) - (njCos(M(s32, a0, 0xa8)) * 1e+01f));
    M(s32, v4, 0x44) = 1;
    M(s32, v4, 0x48) = 1;
    M(s32, v4, 0x4c) = 0;
    v8 = 1;
    vC = 0;
    while (vC < 12) {
        if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v8)) {
            ((struct { u8 pad[112]; struct { f32 a; } e[1]; } *)v4)->e[vC].a = njSqrt((((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x80) - M(f32, v4, 0x3c)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x80) - M(f32, v4, 0x3c))) + ((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x88) - M(f32, v4, 0x40)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x88) - M(f32, v4, 0x40)))));
        } else {
            ((struct { u8 pad[112]; struct { f32 a; } e[1]; } *)v4)->e[vC].a = -1.0f;
        }
        vC = (vC + 1);
        v8 = (v8 << 1);
    }
    func_013520A8(a0);
    vC = 0;
    while (vC < 5) {
        M(f32, ((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x8) = M(f32, ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x8) = M(f32, v4, 0x3c);
        M(f32, ((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x10) = M(f32, ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x10) = M(f32, v4, 0x40);
        M(s32, ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0xc) = 0;
        M(f32, ((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0xc) = 0.1f;
        vC = (vC + 1);
    }
    M(s32, v4, 0xac) = EnvLightAlloc(0x50000);
    EnvLightSetPosition(M(s32, v4, 0xac), M(f32, v4, 0x3c), 1e+02f, M(f32, v4, 0x40));
    EnvLightSetColor(M(s32, v4, 0xac), 1.0f, 3.0f, 1.0f, 0.6f);
    EnvLightSetRange(M(s32, v4, 0xac), 2e+02f, 1e+03f);
    EnvShadowSetLightSlot(M(s32, v4, 0xac));
    M(s32, v4, 0xb0) = 0;
    v10[0] = M(f32, v4, 0x3c);
    *(s32 *)&v10[1] = 0;
    v10[2] = M(f32, v4, 0x40);
    SePlayHeld(0x5fb, ((u8 *)v10));
}
