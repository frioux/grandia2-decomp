#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_0100DFB8(s32);

void func_0100D1C0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x6c) <= 0) return;
    v8 = (v4 + 236);
    vC = 0;
    for (; vC < 10; vC = (vC + 1), v8 = (v8 + 8)) {
        if (*(s32 *)v8 <= 0) continue;
        switch (*(s32 *)v8) {
        case 1:
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.020833334f);
            if (1.0f <= M(f32, v8, 0x4)) {
                M(f32, v8, 0x4) = 1.0f;
                (*(s32 *)v8)++;
            }
            if (!((!(M(s32, v4, 0x6c) < 10) || (((struct { u8 pad[236]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a > 0)) || !(0.5f <= M(f32, v8, 0x4)))) {
                ((struct { u8 pad[240]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a = 0;
                ((struct { u8 pad[236]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a = 1;
                M(s32, v4, 0x6c)++;
                if (M(s32, v4, 0x6c) == 6) {
                    SePlayHeld(0x864, 0);
                    M(s32, v4, 0xe4) = 1;
                    M(s32, v4, 0xe8) = 0;
                }
            }
            break;
        case 2:
            break;
        }
    }
    if (M(s32, v4, 0xe4) < 2) {
        M(f32, v4, 0x74) = (M(f32, v4, 0x74) + 0.00390625f);
        if (1.0f < M(f32, v4, 0x74)) {
            M(f32, v4, 0x74) = 1.0f;
        }
        EnvLightSetIntensity(M(s32, v4, 0x70), M(f32, v4, 0x74));
    }
    if (M(s32, v4, 0xe4) > 0) {
        switch (M(s32, v4, 0xe4)) {
        case 1:
            M(f32, v4, 0xe8) = (M(f32, v4, 0xe8) + 0.0052083335f);
            if (1.0f <= M(f32, v4, 0xe8)) {
                M(f32, v4, 0xe8) = 1.0f;
                M(s32, v4, 0xe4)++;
            }
            break;
        case 2:
            break;
        case 3:
            M(f32, v4, 0xe8) = (M(f32, v4, 0xe8) - 0.010416667f);
            if (M(f32, v4, 0xe8) <= 0.0f) {
                M(s32, v4, 0xe8) = 0;
                M(s32, v4, 0xe4) = 0;
                EnvLightFree(M(s32, v4, 0x70));
                M(s32, v4, 0x70) = -1;
            } else {
                EnvLightSetIntensity(M(s32, v4, 0x70), M(f32, v4, 0xe8));
            }
            vC = (v4 + 236);
            v8 = 0;
            while (v8 < 10) {
                M(f32, vC, 0x4) = M(f32, v4, 0xe8);
                v8 = (v8 + 1);
                vC = (vC + 8);
            }
            break;
        }
        ModelTreeScrollUv(M(s32, v4, 0xc), 0, 4);
    }
    if (!(((M(s32, v4, 0x6c) <= 0) || !(0.0f < M(f32, v4, 0xf0))) || !(M(s32, v4, 0xe4) < 3))) {
        v10 = (((f32)(M(s32, v4, 0x6c))) * 0.33f);
        for (; 0.0f < v10; v10 = (v10 - 1.0f)) {
            if (!(1.0f <= v10)) {
                if (!((((f32)(syRand())) / 32768.0f) < v10)) continue;
            }
            func_0100DFB8(a0);
        }
    }
}
