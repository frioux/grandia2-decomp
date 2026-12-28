#include "common.h"

extern void OccEnd(s16 *);
extern s32 func_002075C0(s32, s32, s32);

void OccTrapForwardStart(s16 *arg0) {
    if (func_002075C0(0x19, 0, 1) != 0) {
        OccEnd(arg0);
        return;
    }
    *arg0 = 1;
}
