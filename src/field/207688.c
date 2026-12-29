#include "common.h"

extern s32 gFldInputLock;

void FldInputLockSet(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        gFldInputLock |= 1 << arg0;
        return;
    }
    gFldInputLock = (s32) (gFldInputLock & (~(1 << arg0)));
}
