#include "common.h"

extern void FlushCache(s32);
extern void func_002608F8();
extern void func_00260A40();
extern void func_00260A80();
extern void func_00260C10();
extern void func_00260D00();
extern s32 D_002E70D8;

void func_00260798(void) {
    if (D_002E70D8 != 0) {
        func_00260A80();
        func_00260C10();
        FlushCache(0);
        func_00260D00();
        func_002608F8();
        func_00260A40();
    }
}
