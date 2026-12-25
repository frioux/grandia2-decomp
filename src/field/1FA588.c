#include "common.h"

extern void func_00191B28(s32);
extern void func_0019D180();
extern void func_001C60A0();
extern void func_001E3B18();
extern void func_001F2BE8();
extern void func_001F7510();
extern s32 D_00239424;
extern u8 D_002397E8;
extern u8 D_002397EA;

void func_001FA588(void) {
    func_001F7510();
    func_001C60A0();
    func_001F2BE8();
    func_001E3B18();
    func_0019D180();
    if ((D_002397EA == 0) && (D_002397E8 != 2)) {
        func_00191B28(2);
    }
    D_00239424 += 1;
}
