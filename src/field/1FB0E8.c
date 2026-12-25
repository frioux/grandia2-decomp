#include "common.h"

extern void func_001FADE0(s32);
extern void func_00207558(s32);
extern s32 D_00239448;

void func_001FB0E8(s32 arg0) {
    func_00207558(3);
    func_001FADE0(arg0);
    D_00239448 = arg0;
}
