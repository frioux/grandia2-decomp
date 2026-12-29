#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x5C];
} Unk00187B28;

extern Unk00187B28 *gCardPorts;

Unk00187B28 *CardGetPort(s32 index) {
    return &gCardPorts[index];
}

s32 CardLoadFile(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = (*(s32 (**)())func_00253088Slot)();
    var_v0 = -1;
    if (temp_v0 > 0) {
        var_v0 = mcReadStart(arg0, arg1, arg2, temp_v0);
    }
    return var_v0;
}
