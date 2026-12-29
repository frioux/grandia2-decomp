#include "common.h"

extern void *func_0020D248(s32);

typedef struct {
    u8 pad0[0x8];
    u16 unk8;
} S228030_temp_v0;

void func_00228030(void) {
    S228030_temp_v0 *temp_v0;

    temp_v0 = func_0020D248(8);
    temp_v0->unk8 = (u16) (temp_v0->unk8 & 0xFFBF);
}
