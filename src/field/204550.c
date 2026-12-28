#include "common.h"

extern s32 func_002045D0(s32);
extern s32 D_002395B4;

s32 EvtScnrInputUpdate(s32 arg0) {
    void *temp_s1;
    temp_s1 = D_002395B4 + (arg0 * 0x5C);
    if (((*((s32 *) (((u8 *) temp_s1) + 0x50))) != 0) && ((*((s32 (**)(s32)) 0x1002A0))(arg0) == 0)) {
        (*((s32 (**)(s32)) 0x1002A4))(arg0);
        *((s32 *) (((u8 *) temp_s1) + 0x50)) = 0;
        return func_002045D0(arg0);
    }
}
