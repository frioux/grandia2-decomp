#include "common.h"

extern f32 D_00165638;
extern f32 D_0016D940[];
extern s32 D_0016D950;
extern s32 D_0016D954;
extern f32 D_00165CE8[];

void func_0012BC50(void) {
    f32 v = (1.0f - D_00165638) * 512.0f;

    D_0016D940[0] = 1.0f;
    D_0016D940[3] = 1.0f;
    D_0016D940[2] = 1.0f;
    D_0016D940[1] = 1.0f;
    D_0016D950 = 0;
    D_0016D954 = 0;
    D_00165CE8[11] = v;
    D_00165CE8[19] = v - 510.0f;
}
