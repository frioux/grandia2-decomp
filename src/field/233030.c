#include "common.h"

typedef struct {
    u8 pad0[0x4];
    s32 unk4;
} S233030_arg0;

void *func_00233030(S233030_arg0 *arg0) {
    s32 temp_new;
    temp_new = (u8 *) arg0 + 8;
    return temp_new + ((arg0->unk4) * 4);
}
