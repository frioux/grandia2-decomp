#include "common.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
} Unk17FAB0;
extern Unk17FAB0 D_0017FAB0;

void func_00179418(s32 *a, f32 *b) {
    *a = D_0017FAB0.unkC;
    *b = D_0017FAB0.unk4;
}
