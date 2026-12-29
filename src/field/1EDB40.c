#include "common.h"

extern void OccEnd(s16 *);
extern s32 ScriptFlagTestBit(s32, s32, s32);

void OccTrapForwardStart(s16 *arg0) {
    if (ScriptFlagTestBit(0x19, 0, 1) != 0) {
        OccEnd(arg0);
        return;
    }
    *arg0 = 1;
}
