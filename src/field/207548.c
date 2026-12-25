#include "common.h"

typedef struct {
    u8 pad0[0x524];
    u8 flags[0x21];
} Script;

extern Script *D_0023A358;

extern s32 D_002473FC;
extern s32 D_00247400;

void func_00207548(s32 arg0) {
    D_002473FC = arg0;
}

void func_00207558(s32 arg0) {
    D_00247400 = arg0;
}

s32 func_00207568(void) {
    return D_00247400;
}

void func_00207578(s32 index, s32 bit, s32 value) {
    if (index >= 0) {
        if (index < 0x21) {
            D_0023A358->flags[index] = (D_0023A358->flags[index] & ~(1 << bit)) | (value << bit);
        }
    }
}
