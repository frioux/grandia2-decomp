#include "common.h"

typedef struct {
    u8 unk0[0x5C];
} Unk00187B28;

extern Unk00187B28 *D_00187B28;

Unk00187B28 *func_00179FA8(s32 index) {
    return &D_00187B28[index];
}

s32 func_00179FC0(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = (*(s32 (**)())0x100244)();
    var_v0 = -1;
    if (temp_v0 > 0) {
        var_v0 = (*(s32 (**)(s32, s32, s32, s32))0x100260)(arg0, arg1, arg2, temp_v0);
    }
    return var_v0;
}
