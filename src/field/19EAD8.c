#include "common.h"
#include "slots.h"

extern void func_001A08A8(s32, s32, s32);
extern s32 D_00236E78;
extern s32 D_00236E7C;
extern s32 EvtScnrFlagGet(s32);
extern s32 D_002397C8;

void func_0019EAD8(void) {
    func_001A08A8(D_00236E78, 0, 0x20000);
    func_001A08A8(D_00236E7C, 0, 0x2000);
}

void func_0019EB10(s32 arg0) {
    (*(s32 (**)(s32 *))njSetTextureSlot)(&D_002397C8);
    (*(s32 (**)(s32, s32, s32, s32))func_0025B510Slot)(arg0, D_00236E78, 0x40000000, 0);
    if (EvtScnrFlagGet(0x8DF) != 0) {
        func_0025B510(arg0 + 2, D_00236E7C, 0x40000000, 0);
        return;
    }
    func_0025B510(arg0 + 6, D_00236E7C, 0x40000000, 0);
}
