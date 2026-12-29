#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void func_014C1B10(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    M(s32, a1, 0x30) = *(s32 *)(*(s32 *)btlUnitMaskPtr);
    M(s32, a1, 0x34) = 0;
    M(s32, a1, 0x38) = 0;
    M(s32, a1, 0x3c) = 0;
    M(s32, a1, 0x40) = 0;
    M(f32, a1, 0x50) = -0.9f;
    M(s32, a1, 0x54) = -16;
    M(s32, a1, 0x44) = 0;
    M(s32, a1, 0x48) = 0;
    M(s32, a1, 0x4c) = -1;
    v10 = (a1 + 88);
    v14 = (a1 + 0x1d8);
    UtilFillWords(v10, 96, 0);
    UtilFillWords(v14, 0x1a4, 0);
    vC = ((*(s32 *)btlUnitsPtr) + 0x1bf0);
    v8 = *(s32 *)btlUnitsPtr;
    v1C = 1;
    while (((u32)v8 < vC)) {
        M(s32, v10, 0x4) = 0;
        M(s32, v14, 0x78) = 0;
        if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v1C)) {
            M(s32, a1, 0x44)++;
            M(s32, a1, 0x48)++;
            *(s32 *)v10 = v8;
            M(s32, v10, 0x8) = 0;
            M(s32, v10, 0xc) = M(s32, v10, 0x14) = ((s32)((((f32)(syRand())) / 32768.0f) * 255.0f));
            M(s32, v10, 0x10) = M(s32, v10, 0x18) = 0;
            M(s32, v10, 0x1c) = (((s32)((((f32)(syRand())) / 32768.0f) * 2e+01f)) + 60);
            v18 = 0;
            while (v18 < 4) {
                ((struct { u8 pad[4]; struct { f32 a; u8 p[24]; } e[1]; } *)v14)->e[v18].a = 0.3f;
                ((struct { u8 pad[12]; struct { f32 a; u8 p[24]; } e[1]; } *)v14)->e[v18].a = (v18 & 1 ? 0.0f : 1.0f);
                ((struct { u8 pad[16]; struct { f32 a; u8 p[24]; } e[1]; } *)v14)->e[v18].a = (v18 & 2 ? 0.0f : 1.0f);
                ((struct { u8 pad[20]; struct { s32 a; u8 p[24]; } e[1]; } *)v14)->e[v18].a = 0;
                ((struct { u8 pad[24]; struct { s32 a; u8 p[24]; } e[1]; } *)v14)->e[v18].a = 0;
                v18 = (v18 + 1);
            }
            M(s32, v14, 0x70) = v8;
            M(s32, v14, 0x74) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
            M(s32, v14, 0x78) = 0;
            M(s32, v14, 0x80) = 0;
            M(s32, v14, 0x84) = 0;
            M(f32, v14, 0x88) = 1.5e+02f;
        }
        v8 = (v8 + 0x254);
        v10 = (v10 + 32);
        v14 = (v14 + 140);
        v1C = (v1C << 1);
    }
}
