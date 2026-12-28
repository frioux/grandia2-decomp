#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01004630(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 0x154);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.0625f);
        if (1.0f <= M(f32, v8, 0x8)) {
            M(f32, v8, 0x8) = 1.0f;
        }
        M(f32, v8, 0xc) = (njSin(((M(s32, v8, 0x4)) * 0x2c0)) + 0.3f);
        if (M(s32, v8, 0x4) >= 32) {
            (*(s32 *)v8)++;
        }
        break;
    case 2:
        break;
    case 3:
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + 0.03125f);
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) - 0.03125f);
        if (M(f32, v8, 0x8) <= 0.0f) {
            *(s32 *)v8 = 0;
            sdStop(M(s32, v8, 0x28));
        }
        break;
    }
    vC = 0;
    while (vC < 2) {
        if (((struct { u8 pad[16]; struct { f32 a; } e[1]; } *)v8)->e[vC].a <= 0.0f) {
            if ((((f32)syRand()) / 32768.0f) <= (1.5f - (((struct { u8 pad[16]; f32 b[2]; } *)v8)->b[vC ? 0 : 1] * 2.0f))) {
                ((struct { u8 pad[16]; struct { f32 a; } e[1]; } *)v8)->e[vC].a = 1.5f;
                v10 = (((f32)syRand()) / 32768.0f);
                if (v10 < 0.25f) {
                    ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = 0;
                } else if (v10 < 0.5f) {
                    ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = 1;
                } else if (v10 < 0.75f) {
                    ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = 2;
                } else {
                    ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = 3;
                }
                if (((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a == ((struct { u8 pad[24]; s32 b[2]; } *)v8)->b[vC ? 0 : 1]) {
                    ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a--;
                    if (((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a < 0) {
                        ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = 3;
                    }
                }
                ((struct { u8 pad[32]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
            }
        } else {
            ((struct { u8 pad[16]; struct { f32 a; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[16]; struct { f32 a; } e[1]; } *)v8)->e[vC].a - 0.0625f);
            ((struct { u8 pad[32]; struct { s32 a; } e[1]; } *)v8)->e[vC].a += !vC ? 0x100 : -0x100;
        }
        vC = (vC + 1);
    }
    M(s32, v8, 0x4)++;
}
