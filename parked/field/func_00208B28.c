/* score 10 - same size, a few registers or instructions in another order */
/* operand order of the addu. */
#pragma nosched
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
} S23A848;

extern S23A848 D_0023A848;

void func_00208B28(u32 size) {
    D_0023A848.unk10 += size;
}
