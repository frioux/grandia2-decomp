#include "common.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
} Unk17FAB0;
extern Unk17FAB0 endingFade;

void func_00179418(s32 *a, f32 *b) {
    *a = endingFade.unkC;
    *b = endingFade.unk4;
}
