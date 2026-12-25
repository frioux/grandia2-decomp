#include "common.h"

extern s32 D_0017043C;
extern s32 D_00170440;
extern s32 D_00170444;

s32 ArchiveOpen(s32 arg0, s32 arg1) {
    s32 temp_a1;
    s32 temp_v1;
    (*((s32 (**)(s32, s32, s32, s32)) 0x100030))(D_00170440, arg0, D_0017043C + D_00170444, arg1);
    temp_v1 = D_00170444 + (*((s32 (**)(s32)) 0x100024))(D_00170440);
    temp_a1 = D_00170440;
    D_00170440 = temp_a1 + 1;
    D_00170444 = temp_v1;
    return temp_a1;
}
