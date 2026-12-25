#include "common.h"

s32 func_001FA328(void) {
    return 0;
}

typedef struct {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed;
} Pad;

extern Pad *D_00239838;
extern s8 D_002397FD;
extern void func_00207578(s32, s32, s32);
extern s32 func_002075C0(s32, s32, s32);

void func_001FA330(void) {
    if ((D_00239838->held & 0x202) == 0x202 && (D_00239838->pressed & 8)) {
        if (D_002397FD == 1) {
            D_002397FD = 0;
            func_00207578(0x19, 7, 0);
        } else if (func_002075C0(0x19, 6, 1) != 0) {
            D_002397FD = ~D_002397FD & 1;
            func_00207578(0x19, 7, D_002397FD);
        }
    }
}
