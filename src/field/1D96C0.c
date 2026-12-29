#include "common.h"

extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);
extern void EvtScnrFlagSet(s32, s32);

s32 ChrTenantOpPlaySe(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    SndPlay(SndAlloc(arg3), arg3);
    return 0;
}

s16 ChrTenantOpHide(s32 arg0, void *arg1) {
    s16 var_v0;
    u16 temp_a0;
    void *temp_v1;
    temp_v1 = *((void **) (((u8 *) arg1) + 0x4C));
    *((u16 *) (((u8 *) arg1) + 8)) = (u16) ((*((u16 *) (((u8 *) arg1) + 8))) & 0xFFFC);
    var_v0 = *((s16 *) (((u8 *) temp_v1) + 8));
    temp_a0 = (u16) (*((s16 *) (((u8 *) temp_v1) + 8)));
    if (var_v0 != 0) {
        if (var_v0 < 0x3E9) {
            EvtScnrFlagSet((temp_a0 + 0xF80) & 0xFFFF, 1);
        } else {
            EvtScnrFlagSet((temp_a0 + 0x618) & 0xFFFF, 1);
        }
        var_v0 = 0;
    }
    return var_v0;
}

s32 ChrTenantOpSetFlags(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 != 0) {
        EvtScnrFlagSet(arg2 & 0xFFFF, 1);
    }
    if (arg3 != 0) {
        EvtScnrFlagSet(arg3 & 0xFFFF, 1);
    }
    return 0;
}

s32 ChrTenantOpGroundOff(s32 arg0, void *arg1) {
    *((u16 *) (((u8 *) arg1) + 8)) = (u16) ((*((u16 *) (((u8 *) arg1) + 8))) & 0xFFFB);
    return 0;
}

s32 ChrTenantOpGroundOn(s32 arg0, void *arg1) {
    *((u16 *) (((u8 *) arg1) + 8)) = (u16) ((*((u16 *) (((u8 *) arg1) + 8))) | 4);
    return 0;
}
