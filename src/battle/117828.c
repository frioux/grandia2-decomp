#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 pad8[3];
    s32 unk14;
    s32 unk18;
} Unk16CC10;

extern Unk16CC10 D_16CC10;

void func_00117828(void) {
    D_16CC10.unk0 = 0;
    D_16CC10.unk14 = 8;
    D_16CC10.unk18 = 6;
}
