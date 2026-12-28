#include "common.h"

void func_00222518(f32 *sin, f32 *cos);
void func_00222500(s32 mode, f32 angle);
void FldMoveCmdGlobalAdd12(s32 code, f32 value);

void func_001A3E50(s32 flag) {
    f32 v[2];

    func_00222518(&v[0], &v[1]);
    func_00222500(0, v[1]);
    if (flag != 0) {
        FldMoveCmdGlobalAdd12(0xF, 1.0f);
    } else {
        FldMoveCmdGlobalAdd12(0xF, 0.0f);
    }
}
