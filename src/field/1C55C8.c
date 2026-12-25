#include "common.h"

extern void func_001C39D8();
extern void func_001C3E78();
extern void func_001C4148(s32);
extern void func_001C5308(void *, s32);
extern s32 D_00246BE8;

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
