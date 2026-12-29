#include "common.h"

extern s32 njPushMatrix(s32);

s32 njPushMatrixEx(void) {
    return njPushMatrix(0);
}
