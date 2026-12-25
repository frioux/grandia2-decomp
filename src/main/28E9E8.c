#include "common.h"

extern s32 func_0028E930();
extern void func_0028E950(s32, s32);

s32 func_0028E9E8(s32 arg0, s32 arg1) {
    s32 temp_s2;

    temp_s2 = func_0028E930();
    func_0028E950(arg0, arg1);
    return temp_s2;
}
