#include "common.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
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
