#include "common.h"

extern s32 *D_00237398;

void func_001A4190(s32 arg0, s32 arg1);

void func_001A4220(s32 bank, s32 index) {
    func_001A4190(D_00237398[bank * 256 + index], 0);
}
