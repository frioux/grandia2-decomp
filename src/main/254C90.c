#include "common.h"

extern s32 D_002E6528;
typedef struct {
    u8 pad0[0x10];
    s32 unk10;
} Streams;
extern Streams *D_002E6AE0;

s32 func_00254C90(void) {
    if (++D_002E6528 >= 2) {
        D_002E6528 = 0;
    }
    return D_002E6528;
}

s32 func_00254CB8(void) {
    return D_002E6AE0->unk10 + 0x1A;
}
