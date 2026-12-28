#include "common.h"
#include "field_msg.h"

extern u8 D_00236E8C;
extern u8 D_00236E8D;
s32 EvtScnrFlagGet(s32 flag);
void func_001A0548(void);
void func_001B8838(void);
void func_001B90D0(void);
void func_001BB458(void);

/* Once a box has closed, gives the field its controls back. */
void MsgFrameEnd(void) {
    D_00236E8D = D_00236E8C;
    if ((gBoxes[0].flags & 4) || (gBoxes[1].flags & 4)) {
        func_001A0548();
        func_001B8838();
        if (!EvtScnrFlagGet(0x8D8)) {
            func_001B90D0();
            func_001BB458();
        }
    }
}
