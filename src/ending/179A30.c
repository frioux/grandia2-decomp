#include "common.h"

s32 FontIsHalfWidth(s32 arg0) {
    return (u32) (arg0 & 0xFFFF) < 0x100U;
}
