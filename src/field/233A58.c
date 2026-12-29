#include "common.h"

extern void *func_002343D8(s32);

typedef struct {
    u8 pad0[0x40];
    s16 unk40;
} S233A58_temp_v0;

void func_00233A58(s32 arg0) {
    S233A58_temp_v0 *temp_v0;
    temp_v0 = func_002343D8(0x1000);
    if (temp_v0 != 0) {
        temp_v0->unk40 = arg0;
    }
}
