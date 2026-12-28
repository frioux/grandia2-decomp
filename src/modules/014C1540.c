#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00102240[];
extern u8 D_00108140[];
extern s32 func_014C13C8(s32, s32);

void func_014C1540(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    vC = 0;
    v8 = (a1 + 0x1d8);
    while (vC < 12) {
        switch (M(s32, v8, 0x78)) {
        case 0:
            break;
        case 1:
            M(s32, v8, 0x80) = 0xffffff;
            M(s32, v8, 0x84) = 0x7f7f7f;
            M(s32, v8, 0x7c) = 0;
            M(s32, v8, 0x78)++;
            break;
        case 2:
            if (M(s32, v8, 0x7c) < 21) {
                v10 = (((f32)(M(s32, v8, 0x7c))) / 2e+01f);
                M(s32, v8, 0x80) = ((((s32)((v10 * v10) * 255.0f)) * 0x1000000) | 0xffffff);
                if (!((M(s32, v8, 0x7c) != 20) || (M(s32, a1, 0x4c) != -1))) {
                    M(s32, a1, 0x4c) = (*(s32 (**)(s32, s32))D_00108140)(0x5ab, 0);
                }
                break;
            } else if (M(s32, v8, 0x7c) < 61) {
                v10 = (((f32)((M(s32, v8, 0x7c)) - 20)) / 4e+01f);
                M(s32, v8, 0x84) = (((s32)((1.0f - (v10 * v10)) * 127.0f)) * 0x10101);
                break;
            }
            if (M(s32, a1, 0x4) == 1) {
                ((struct { u8 pad[92]; struct { s32 a; u8 p[28]; } e[1]; } *)a1)->e[vC].a++;
                (*(s32 (**)(s32, s32))D_00108140)(0x5aa, ((((struct { u8 pad[88]; struct { s32 a; u8 p[28]; } e[1]; } *)a1)->e[vC].a) + 128));
                if (M(s32, a1, 0x30)) {
                    (((struct { u8 pad[0x250]; struct { s32 a; u8 p[136]; } e[1]; } *)a1)->e[func_014C13C8(a0, a1)].a)++;
                }
            }
            M(s32, v8, 0x78)++;
        case 3:
            M(s32, v8, 0x80) = -1;
            M(s32, v8, 0x84) = 0;
            break;
        case 4:
            M(s32, v8, 0x7c) = 0;
            M(s32, v8, 0x78)++;
        case 5:
            if (M(s32, v8, 0x7c) < 41) {
                v10 = (((f32)(M(s32, v8, 0x7c))) / 4e+01f);
                M(s32, v8, 0x80) = ((((s32)((1.0f - (v10 * v10)) * 255.0f)) * 0x10101) | (-0x1000000));
                if (!(((M(s32, v8, 0x7c) != 40) || (M(s32, a1, 0x48) != 1)) || (M(s32, a1, 0x4c) == -1))) {
                    (*(s32 (**)(s32))D_00102240)(M(s32, a1, 0x4c));
                    M(s32, a1, 0x4c) = -1;
                }
                break;
            } else if (M(s32, v8, 0x7c) < 81) {
                v10 = (((f32)((M(s32, v8, 0x7c)) - 40)) / 4e+01f);
                M(s32, v8, 0x80) = (((s32)((1.0f - (v10 * v10)) * 255.0f)) * 0x1000000);
                break;
            }
            M(s32, v8, 0x78)++;
            break;
        case 6:
            M(s32, a1, 0x48)--;
            M(s32, v8, 0x78) = 0;
            break;
        }
        M(s32, v8, 0x74) = ((M(s32, v8, 0x74)) + (M(s32, a1, 0x54)));
        M(s32, v8, 0x7c)++;
        vC = (vC + 1);
        v8 = (v8 + 140);
    }
}
