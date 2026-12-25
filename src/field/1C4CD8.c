#include "common.h"

extern void func_001C39D8();
extern void func_001C3E78();
extern void func_001C4148(s32);
extern void func_001C4A28(void *, s32);
extern s32 D_00246BD8;
extern void func_001C4298(s32);
extern s32 func_001C43D8();
extern s32 D_246BC8;

void func_001C4CD8(s32 arg0) {
    u8 sp[32];
    s32 temp_s0;
    temp_s0 = D_00246BD8;
    func_001C3E78();
    func_001C4148(temp_s0);
    func_001C39D8();
    if (arg0 != 0) {
        func_001C4A28(sp, 1);
        return;
    }
    func_001C4A28(sp, 0);
}

s32 func_001C4D40(void) {
    s32 *new_var;
    u8 sp[32];
    s32 temp_s0;
    s32 temp_s1;
    new_var = &D_246BC8;
    temp_s1 = ((u8 *) new_var) + 0x10;
    temp_s0 = *((s32 *) temp_s1);
    temp_s1 = *((s32 *) (((u8 *) new_var) + 0x18));
    func_001C3E78();
    func_001C39D8();
    func_001C4A28(sp, 1);
    func_001C4148(temp_s0);
    if (((!temp_s1) && (!temp_s1)) && (!temp_s1)) {
    }
    func_001C4298(temp_s1);
    return func_001C43D8();
}
