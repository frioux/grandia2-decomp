#include "common.h"

extern void func_0025C5D0(s32);
extern u32 func_0025EF40(void);
extern void func_00257068(s32, s32, s32);
extern void func_0025C5B0(s32, s32, s32);
extern void func_00259688(s32, s32, s32, s32, s32);
extern void func_002595D8(void *, s32);
extern void func_00259598(s32, s32, s32);
extern void func_0025AF58(s32);
extern char D_002E5090[];

void func_00251760(void) {
    s32 size;

    func_0025C5D0(0);
    switch (func_0025EF40()) {
    case 0:
        size = 1;
        break;
    case 1:
        size = 0x38;
        break;
    case 2:
        size = 0x38;
        break;
    default:
        size = 0x38;
        break;
    }
    func_00257068(size, 0, 1);
    func_0025C5B0(0, 0, 0);
    func_00259688(-800000, 0, 200000, 0, 0);
    func_002595D8(D_002E5090, 0x40);
    func_00259598(0, 0, 0);
    func_0025AF58(0xC);
}

