#include "common.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} E;
extern E D_00B322A8[];

s32 func_00269C68(u32 a) {
    s32 i;

    for (i = 0; i < 0x578; i++) {
        if ((D_00B322A8[i].unk8 & 2) && D_00B322A8[i].unk0 + D_00B322A8[i].unk4 == a) {
            return i;
        }
    }
    return -1;
}
