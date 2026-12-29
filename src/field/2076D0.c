#include "common.h"

extern s32 gFldInputLock;

s32 FldInputLockGet(s32 arg0) {
    return (((s32) gFldInputLock) >> arg0) & 1;
}
