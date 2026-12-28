/* score 2056 (1596 bytes, disc 1592); o0.py's reading, not yet hand-finished */
#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A44[];
extern u8 D_00101970[];
extern u8 D_00102240[];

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
        M(f32, v8, 0xc) = ((*(f32 (**)(s32))D_00100A44)(((M(s32, v8, 0x4)) * 0x2c0)) + 0.3f);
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
            (*(s32 (**)(s32))D_00102240)(M(s32, v8, 0x28));
        }
        break;
    }
    vC = 0;
    while (vC < 2) {
        if (((struct { u8 pad[16]; struct { f32 a; } e[1]; } *)v8)->e[vC].a <= 0.0f) {
            if ((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) <= (1.5f - (*(f32 *)((v8 + 16) + (!vC ? 4 : 0)) * 2.0f))) {
                ((struct { u8 pad[16]; struct { f32 a; } e[1]; } *)v8)->e[vC].a = 1.5f;
                v10 = (((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f);
                if (v10 < 0.25f) {
                    ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = 0;
                } else if (v10 < 0.5f) {
                    ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = 1;
                } else if (v10 < 0.75f) {
                    ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = 2;
                } else {
                    ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = 3;
                }
                if (((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a == *(s32 *)((v8 + 24) + (!vC ? 4 : 0))) {
                    ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a--;
                    if (((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a < 0) {
                        ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = 3;
                    }
                }
                ((struct { u8 pad[32]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = ((s32)((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 65536.0f));
            }
        } else {
            ((struct { u8 pad[16]; struct { f32 a; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[16]; struct { f32 a; } e[1]; } *)v8)->e[vC].a - 0.0625f);
            ((struct { u8 pad[32]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = (!vC ? ((((struct { u8 pad[32]; struct { s32 a; } e[1]; } *)v8)->e[vC].a) + 0x100) : ((((struct { u8 pad[32]; struct { s32 a; } e[1]; } *)v8)->e[vC].a) - 0x100));
        }
        vC = (vC + 1);
    }
    M(s32, v8, 0x4)++;
}
