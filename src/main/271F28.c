#include "common.h"

typedef struct {
    u32 id;
    s32 unk4;
    s32 unk8;
} E;
extern s32 D_003E98F0[];
extern E D_DBBEA0[];

void func_00271F28(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        D_003E98F0[i] = 0;
    }
    for (i = 0; i < 0x14F; i++) {
        D_DBBEA0[i].id = -1;
        D_DBBEA0[i].unk4 = 0;
        D_DBBEA0[i].unk8 = 0;
    }
}
