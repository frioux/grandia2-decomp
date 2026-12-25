#include "common.h"

extern volatile s32 D_0040FF60;
s32 vblankCount(void) {
    return D_0040FF60;
}
