#include "common.h"

extern void func_001C39D8();
extern void func_001C3E78();
extern void func_001C4148(s32);
extern void func_001C5308(void *, s32);
extern s32 D_00246BE8;
extern void func_001C4298(s32);
extern s32 func_001C43D8();
extern s32 D_246BC8;

void func_001C55C8(s32 arg0) {
    u8 sp[32];
    s32 temp_s1;
    temp_s1 = D_00246BE8;
    func_001C3E78();
    func_001C39D8();
    if (arg0 != 0) {
        func_001C5308(sp, 1);
    } else {
        func_001C5308(sp, 0);
    }
    func_001C4148(temp_s1);
}

s32 func_001C5630(void) {
    u8 sp[32];
    unsigned int temp_s0;
    u8 *new_var;
    s32 temp_s1;
    new_var = (u8 *) (&D_246BC8);
    temp_s1 = new_var + 0x20;
    temp_s0 = *((s32 *) temp_s1);
    temp_s1 = *((s32 *) (((u8 *) (&D_246BC8)) + 0x28));
    func_001C3E78();
    func_001C39D8();
    func_001C5308(sp, 1);
    func_001C4148(temp_s0);
    func_001C4298(temp_s1);
    return func_001C43D8();
}
