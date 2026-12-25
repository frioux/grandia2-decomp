#include "common.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    f32 fade;
    f32 fadeStep;
} Unk00187B08;

extern Unk00187B08 D_00187B08;

void func_00179CA0(s32 a, f32 b) {
    D_00187B08.unkC = a;
    D_00187B08.unk4 = b;
}

void func_00179CB8(s32 *a, f32 *b) {
    *a = D_00187B08.unkC;
    *b = D_00187B08.unk4;
}

void func_00179CD8(s32 mode) {
    switch (mode) {
    case 0:
        D_00187B08.unk0 = 1;
        D_00187B08.fadeStep = -0.06f;
        D_00187B08.fade = 0.0f;
        break;
    case 1:
        D_00187B08.unk0 = 1;
        D_00187B08.fade = 1.0f;
        D_00187B08.fadeStep = 0.06f;
        break;
    }
}
