#include "common.h"

extern void func_0018E3D0(s32 *);

void func_0018E340(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp[16];
    func_0018E3D0(sp);
    (*((s32 (**)(s32, s32 *)) 0x1019A8))(arg0, sp);
    if (arg2 & 2) {
        if (arg2) {
            (*((s32 (**)()) 0x1019A8))(arg0, STR_0023F4A8);
            return;
        } else {
            (*((s32 (**)()) 0x1019A8))(arg0, STR_0023F4A8);
            return;
        }
    }
    if (arg2 & 4) {
        (*((s32 (**)()) 0x1019A8))(arg0, STR_0023F4B0);
    }
}
