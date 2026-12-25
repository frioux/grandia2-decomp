#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];

void func_016D25E8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v8 = (a0 + 20);
    v4 = 0;
    while (v4 < 4) {
        switch (*(s32 *)v8) {
        case 0:
            if (M(s32, v8, 0x4) >= 0) {
                M(f32, v8, 0x8) = (((f32)(M(s32, v8, 0x4))) / 64.0f);
                M(f32, v8, 0xc) = (((1.0f - (*(f32 (**)(s32))D_00100A44)(((M(s32, v8, 0x4)) * 0x100))) * 8.0f) + 1.4f);
                if (M(s32, v8, 0x4) >= 64) {
                    M(s32, v8, 0x4) = 0;
                    *(s32 *)v8 = 10;
                }
            }
            break;
        case 10:
            break;
        case 11:
            M(s32, v8, 0x4) = 0;
            (*(s32 *)v8)++;
        case 12:
            if (M(s32, v8, 0x4) >= 0) {
                M(f32, v8, 0x8) = (1.0f - (((f32)(M(s32, v8, 0x4))) / 128.0f));
                M(f32, v8, 0xc) = (((1.0f - (*(f32 (**)(s32))D_00100598)(((M(s32, v8, 0x4)) * 128))) * 8.0f) + 1.4f);
                if (M(s32, v8, 0x4) >= 128) {
                    M(s32, v8, 0x8) = 0;
                    (*(s32 *)v8)++;
                }
            }
            break;
        }
        M(s32, v8, 0xc0) = ((M(s32, v8, 0xc0)) - 0x100);
        vC = 43;
        while (vC >= 0) {
            ((struct { u8 pad[12]; struct { f32 a; } e[1]; } *)v8)->e[(vC + 1)].a = ((struct { u8 pad[12]; struct { f32 a; } e[1]; } *)v8)->e[vC].a;
            vC = (vC - 1);
        }
        vC = 43;
        while (vC >= 0) {
            ((struct { u8 pad[192]; struct { s32 a; } e[1]; } *)v8)->e[(vC + 1)].a = ((struct { u8 pad[192]; struct { s32 a; } e[1]; } *)v8)->e[vC].a;
            vC = (vC - 1);
        }
        M(s32, v8, 0x4)++;
        v4 = (v4 + 1);
        v8 = (v8 + 0x174);
    }
}
