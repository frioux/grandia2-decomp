#include "common.h"
#include "slots.h"

extern s32 McWorkReset(s32);
extern s32 gMcWork;

s32 EvtScnrInputUpdate(s32 arg0) {
    void *temp_s1;
    temp_s1 = gMcWork + (arg0 * 0x5C);
    if (((*((s32 *) (((u8 *) temp_s1) + 0x50))) != 0) && (mcStat(arg0) == 0)) {
        mcUnmount(arg0);
        *((s32 *) (((u8 *) temp_s1) + 0x50)) = 0;
        return McWorkReset(arg0);
    }
}
