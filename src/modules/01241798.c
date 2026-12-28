#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern s32 func_01241DC0(s32, s32, s32, s32);
extern s32 func_01241F60(s32, s32, s32, s32);
extern s32 func_012422F0(s32, s32, s32, s32);

s32 func_01241798(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    s32 v20;
    f32 v24;
    v1C = a3;
    v10 = a2;
    v14 = (s32)((u8 *)&((struct { u8 b[0x2050]; } *)a2)[a3]);
    v18 = 0;
    while (((u32)v10 < v14)) {
        v20 = 1;
        M(s32, v10, 0x4)++;
        switch (*(s32 *)v10) {
        case 0:
            if (M(s32, v10, 0x4) < 25) {
                M(s32, v10, 0x30) = (((s32)((((double)(njSin(((((M(s32, v10, 0x4)) * 0x4000) / 24) + 0xc000)))) + 1.0) * 4096.0)) - 0x400);
                v24 = ((njCos((((M(s32, v10, 0x4)) * 0x8000) / 24)) * -0.5f) + 0.5f);
                M(f32, v10, 0x38) = ((v24 * 0.5f) + 0.5f);
                M(f32, v10, 0x3c) = (v24 * (((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f));
                if (M(s32, v10, 0x4) == 24) {
                    M(s32, v10, 0x204c) = ((M(s32, v10, 0x204c)) | 6);
                    M(f32, v10, 0x3c) = 1.0f;
                    M(s32, v10, 0x4) = 0;
                    (*(s32 *)v10)++;
                }
            }
            break;
        case 1:
            if (M(s32, v10, 0x4) < 53) {
                M(s32, v10, 0x30) = (((s32)(njSin((((M(s32, v10, 0x4)) * 0x4000) / 52)) * 1.28e+04f)) + 0xc00);
                if (M(s32, v10, 0x4) == 52) {
                    (*(s32 *)v10)++;
                }
            }
            break;
        case 2:
            M(s32, v10, 0x4) = 0;
            break;
        case 3:
            if (M(s32, v10, 0x4) < 33) {
                if (M(f32, v10, 0x38) < 0.0f) {
                    M(f32, v10, 0x38) = (M(f32, v10, 0x38) * -1.0f);
                }
                M(f32, v10, 0x38) = (M(f32, v10, 0x38) - 0.03125f);
                if (((((f32)(syRand())) / 32768.0f) < ((1.0f - M(f32, v10, 0x38)) * 0.5f))) {
                    M(f32, v10, 0x38) = (M(f32, v10, 0x38) * -1.0f);
                }
                if (M(s32, v10, 0x4) == 16) {
                    M(s32, v10, 0x24c) = 10;
                }
            } else {
                (*(s32 *)v10)++;
            }
            break;
        case 4:
            v20 = (v20 - 1);
            break;
        }
        M(Block12, v10, 8) = *(Block12 *)(UnitPartPosition(*(s32 *)a0, ((struct { u8 pad[0x1dc]; struct { s32 a; } e[1]; } *)a1)->e[v18].a));
        M(f32, v10, 0x34) = (njSin(M(s32, v10, 0x30)) * (M(f32, v10, 0xc) / njCos(M(s32, v10, 0x30))));
        v20 = (v20 + (func_01241DC0(a1, v10, (v10 + 64), 32)));
        v20 = (v20 + (func_01241F60(a1, v10, (v10 + 0x24c), 0x100)));
        v20 = (v20 + (func_012422F0(a1, v10, (v10 + 0x164c), 64)));
        if (!v20) {
            v1C = (v1C - 1);
        }
        v10 = (v10 + 0x2050);
        v18 = (v18 + 1);
    }
    return v1C;
}
