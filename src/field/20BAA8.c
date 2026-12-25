#include "common.h"

extern void *func_0020D248();
extern s8 D_248580;

void func_0020BAA8(s32 arg0) {
    s32 *var_a0;
    void *temp_v0;
    temp_v0 = func_0020D248();
    if (temp_v0 != 0) {
        (*((s32 (**)(s32)) 0x1008AC))(*((s32 *) (((u8 *) (*((void **) (((u8 *) temp_v0) + 0x24)))) + 0x64)));
        var_a0 = &D_248580;
        do {
            if (((*((s8 *) (((u8 *) var_a0) + 1))) != 0) && ((*((s8 *) (((u8 *) var_a0) + 0))) == arg0)) {
                *((s32 *) (((u8 *) var_a0) + 8)) = (s32) (*((s32 *) (((u8 *) var_a0) + 4)));
                *((s32 *) (((u8 *) var_a0) + 0x14)) = (s32) (*((s32 *) (((u8 *) var_a0) + 0x10)));
                *((s8 *) (((u8 *) var_a0) + 1)) = 0;
                *((s8 *) (((u8 *) var_a0) + 2)) = 0;
                *((s8 *) (((u8 *) var_a0) + 0)) = 0;
                *((s8 *) (((u8 *) var_a0) + 3)) = 0;
            }
            var_a0 += 7;
        }
        while (((s32) var_a0) < ((s32) ((&D_248580) + 0x8C)));
    }
}
