#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} S249298;

extern S249298 D_00249298;
extern f32 D_00239E14;

void func_00213A38(S249298 *src, f32 scale) {
    D_00249298 = *src;
    D_00239E14 = scale;
    D_00249298.unk4 *= scale;
    (*(void (**)(S249298 *))njSetScreenSlot)(&D_00249298);
}
