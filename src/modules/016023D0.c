#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100930[];
extern u8 D_00100A88[];

void func_016023D0(s32 a0) {
    s32 pad4;
    s32 pad8;
    s32 padC;
    struct { f32 x, y, z, u, v; s32 c; } s[4];
    s32 v70;
    s32 pad74;
    s32 pad78;
    s32 pad7C;
    u8 v80[0x40];
    u8 vC0[0x30];
    s32 vF0;
    s32 padF4;
    s32 padF8;
    s32 padFC;
    f32 v100[4];
    s32 v110;
    f32 v114;
    s32 v118;
    s32 v11C;
    s32 v120;
    s32 v124;
    v110 = (((u32)(M(f32, a0, 0x1c) * 255.0f)) * 0x1010101);
    v100[0] = (M(f32, a0, 0x10) - M(f32, a0, 0x4));
    v100[1] = (M(f32, a0, 0x14) - M(f32, a0, 0x8));
    v100[2] = (M(f32, a0, 0x18) - M(f32, a0, 0xc));
    v114 = (*(f32 (**)(s32))njUnitVectorSlot)(((u8 *)v100));
    v11C = ((s32)((((double)acosf(v100[1])) * 65536.0) / 6.283184));
    v120 = ((s32)((((double)atan2f(v100[0], v100[2])) * 65536.0) / 6.283184));
    v124 = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
    vF0 = ((u8 *)vC0);
    *(f32 *)vF0 = (((-(M(f32, a0, 0x20))) * 1.5f) * M(f32, a0, 0x1c));
    M(s32, vF0, 0x4) = 0;
    M(s32, vF0, 0x8) = 0;
    vF0 = (vF0 + 12);
    *(f32 *)vF0 = ((M(f32, a0, 0x20) * 1.5f) * M(f32, a0, 0x1c));
    M(s32, vF0, 0x4) = 0;
    M(s32, vF0, 0x8) = 0;
    vF0 = (vF0 + 12);
    *(f32 *)vF0 = (((-(M(f32, a0, 0x20))) * 1.5f) * M(f32, a0, 0x1c));
    M(f32, vF0, 0x4) = v114;
    M(s32, vF0, 0x8) = 0;
    vF0 = (vF0 + 12);
    *(f32 *)vF0 = ((M(f32, a0, 0x20) * 1.5f) * M(f32, a0, 0x1c));
    M(f32, vF0, 0x4) = v114;
    M(s32, vF0, 0x8) = 0;
    s[0].c = s[1].c = s[2].c = s[3].c = v110;
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture(*(s32 *)a0);
    njSetTextureNum(0);
    njDrawTexture3DExStart(1);
    v118 = 0;
    while (v118 < 2) {
        njUnitMatrix(((u8 *)v80));
        (*(s32 (**)(s32, s32))D_00100A88)(((u8 *)v80), (a0 + 4));
        njRotateXYZ(((u8 *)v80), v11C, v120, 0);
        njRotateY(((u8 *)v80), (s32)((u8 *)&((struct { u8 b[0x4000]; } *)v124)[v118]));
        v70 = ((u8 *)s);
        M(f32, v70, 0xc) = s[2].u = ((*(f32 (**)(f32))D_00100930)(((((f32)syRand()) / 32768.0f) * 3.0f)) * 0.5f);
        if ((M(f32, v70, 0xc) < 0.25f) || (0.75f < M(f32, v70, 0xc))) {
            s[1].u = s[3].u = 0.5f;
        } else {
            s[1].u = s[3].u = (*(f32 (**)(f32))D_00100930)(((((f32)syRand()) / 32768.0f) * 2.0f));
        }
        M(f32, v70, 0x10) = s[1].v = (((f32)syRand()) / 32768.0f);
        s[2].v = s[3].v = (M(f32, v70, 0x10) + ((v114 / ((2.0f - M(f32, a0, 0x1c)) * 1024.0f)) * (((((f32)syRand()) / 32768.0f) * 2.0f) + 0.5f)) * (((((f32)syRand()) / 32768.0f) < 0.5f) ? -1.0f : 1.0f));
        vF0 = ((u8 *)vC0);
        njCalcPoint(((u8 *)v80), vF0, v70);
        vF0 = (vF0 + 12);
        v70 = (v70 + 24);
        njCalcPoint(((u8 *)v80), vF0, v70);
        vF0 = (vF0 + 12);
        v70 = (v70 + 24);
        njCalcPoint(((u8 *)v80), vF0, v70);
        vF0 = (vF0 + 12);
        v70 = (v70 + 24);
        njCalcPoint(((u8 *)v80), vF0, v70);
        njDrawTexture3DExSetData(((u8 *)s), 4);
        v118 = (v118 + 1);
    }
    njDrawTexture3DExEnd();
}
