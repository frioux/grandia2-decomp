#include "common.h"

extern void func_00268EE8(s32, s32 *, s32);

void func_002591A0(s32 *out, s32 b) {
    s32 t[3];
    func_00268EE8(2, t, b);
    out[0] = t[0];
    out[1] = t[1];
    out[2] = t[2];
}
