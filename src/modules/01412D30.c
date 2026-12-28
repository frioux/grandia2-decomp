#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

typedef struct { s32 w[4]; } Block16;

extern u8 D_00100A88[];

void func_01412D30(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    struct { f32 x, y, z; s32 c; } v10[14];
    f32 vF0[4];
    f32 v100[1];
    s32 v104;
    s32 v108;
    s32 v10C;
    s16 v110;
    s16 v112;
    s16 v114;
    s16 v116;
    s16 v118;
    s16 v11A;
    s16 v11C;
    s16 v11E;
    s16 v120;
    s16 v122;
    s32 pad124;
    s32 pad128;
    s32 pad12C;
    u8 v130[0x40];
    f32 v170[4];
    f32 v180[4];
    f32 v190[4];
    s32 v1A0;
    s32 v1A4;
    s32 v1A8;
    s32 v1AC;
    s32 v1B0;
    f32 v1B4;
    f32 v1B8;
    f32 v1BC;
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    vF0[3] = v100[0] = (((((f32)syRand()) / 32768.0f) * 0.4f) + 0.8f);
    v104 = 0;
    v108 = (a1 + 20);
    v10C = ((u8 *)&v110);
    v112 = 32;
    v110 = 32;
    v114 = v116 = (v110 >> 1);
    v11A = 0;
    v118 = 0;
    v11E = 255;
    v11C = 255;
    v122 = 0;
    v120 = 0;
    v1A0 = (a1 + 0x1e4);
    v1A4 = (a1 + 0x4284);
    for (; (u32)v1A0 < v1A4; v1A0 = (v1A0 + 0x2050)) {
        if (M(f32, v1A0, 0x38) < 0.0f) continue;
        v190[0] = v190[1] = v190[2] = v190[3] = M(f32, v1A0, 0x38);
        njSetConstantMaterial(((u8 *)v190));
        *(Block12 *)((u8 *)vF0) = M(Block12, v1A0, 8);
        njDrawSprite3D(((u8 *)vF0), 0, 50);
        v1BC = (((f32)syRand()) / 32768.0f);
        v1B0 = (((((u32)(M(f32, v1A0, 0x38) * 255.0f)) * 0x1000001) | (((u32)((((v1BC * 0.5f) + 0.5f) * M(f32, v1A0, 0x38)) * 255.0f)) * 0x10000)) | (((u32)((((v1BC * 0.75f) + 0.25f) * M(f32, v1A0, 0x38)) * 255.0f)) * 0x100));
        v180[0] = ((M(f32, v1A0, 0x14) + (M(f32, v1A0, 0x20) * M(f32, v1A0, 0x34))) - M(f32, v1A0, 0x8));
        v180[1] = ((M(f32, v1A0, 0x18) + (M(f32, v1A0, 0x24) * M(f32, v1A0, 0x34))) - M(f32, v1A0, 0xc));
        v180[2] = ((M(f32, v1A0, 0x1c) + (M(f32, v1A0, 0x28) * M(f32, v1A0, 0x34))) - M(f32, v1A0, 0x10));
        v1B8 = (*(f32 (**)(s32))njUnitVectorSlot)(((u8 *)v180));
        njUnitMatrix(((u8 *)v130));
        (*(s32 (**)(s32, s32))D_00100A88)(((u8 *)v130), (v1A0 + 8));
        njRotateXYZ(((u8 *)v130), ((s32)((((double)acosf(v180[1])) * 65536.0) / 6.283184)), ((s32)((((double)atan2f(v180[0], v180[2])) * 65536.0) / 6.283184)), 0);
        v1A8 = 0;
        while (v1A8 < 14) {
            v170[0] = (njCos(((v1A8 * 0x1e0000) / 0x168)) * 9.0f);
            *(s32 *)&v170[1] = 0;
            v170[2] = (njSin(((v1A8 * 0x1e0000) / 0x168)) * 9.0f);
            njCalcPoint(((u8 *)v130), ((u8 *)v170), ((u8 *)&((struct { struct { u8 b[16]; } e[1]; } *)((u8 *)v10))->e[v1A8]));
            v10[v1A8].c = v1B0;
            ((struct { Block16 e[1]; } *)v10)->e[(v1A8 + 1)] = ((struct { Block16 e[1]; } *)v10)->e[v1A8];
            v10[(v1A8 + 1)].x = (v10[(v1A8 + 1)].x + (v180[0] * 2e+02f));
            v10[(v1A8 + 1)].y = (v10[(v1A8 + 1)].y + (v180[1] * 2e+02f));
            v10[(v1A8 + 1)].z = (v10[(v1A8 + 1)].z + (v180[2] * 2e+02f));
            v1A8 = (v1A8 + 2);
        }
        njDrawPolygon3DExStart(1);
        v1AC = 0;
        v1B4 = 2e+02f;
        while (v1B4 <= v1B8) {
            njDrawPolygon3DExSetData(((u8 *)v10), 14);
            v1A8 = v1AC;
            while (v1A8 < 14) {
                v10[v1A8].x = (v10[v1A8].x + ((v180[0] * 2e+02f) * 2.0f));
                v10[v1A8].y = (v10[v1A8].y + ((v180[1] * 2e+02f) * 2.0f));
                v10[v1A8].z = (v10[v1A8].z + ((v180[2] * 2e+02f) * 2.0f));
                v1A8 = (v1A8 + 2);
            }
            v1AC = (v1AC == 0);
            v1B4 = (v1B4 + 2e+02f);
        }
        if (v1B4 > v1B8) {
            v1B4 = (v1B4 - v1B8);
            v1A8 = (v1AC == 0);
            while (v1A8 < 14) {
                v10[v1A8].x = (v10[v1A8].x - (v180[0] * v1B4));
                v10[v1A8].y = (v10[v1A8].y - (v180[1] * v1B4));
                v10[v1A8].z = (v10[v1A8].z - (v180[2] * v1B4));
                v1A8 = (v1A8 + 2);
            }
            njDrawPolygon3DExSetData(((u8 *)v10), 14);
        }
        njDrawPolygon3DExEnd();
    }
}
