#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} S23B218;

extern S23B218 D_0023B218[8];

void func_00224EE8(s32 arg0, u16 *arg1) {
    arg0 &= 7;
    arg1[0] = D_0023B218[arg0].unk0;
    arg1[1] = D_0023B218[arg0].unk2;
    arg1[2] = D_0023B218[arg0].unk4;
    arg1[3] = D_0023B218[arg0].unk6;
}
