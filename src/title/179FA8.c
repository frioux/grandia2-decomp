#include "common.h"
#include "slots.h"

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

    temp_v0 = (*(s32 (**)())func_00253088Slot)();
    var_v0 = -1;
    if (temp_v0 > 0) {
        var_v0 = func_00253268(arg0, arg1, arg2, temp_v0);
    }
    return var_v0;
}
