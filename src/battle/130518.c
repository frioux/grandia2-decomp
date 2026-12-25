#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0[10];
    s32 unk28;
    s32 unk2C;
} Unk130518;
extern s32 D_0016F2E8[];

void func_00130518(s32 i, s32 a, s32 b) {
    if (i >= 0 && D_0016F2E8[i] != 0) {
        ((Unk130518 *)D_0016F2E8[i])->unk28 = a;
        ((Unk130518 *)D_0016F2E8[i])->unk2C = b;
    }
}
