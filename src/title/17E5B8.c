#include "common.h"

/* true for a one-byte character code */
s32 FontIsHalfWidth(u16 code) {
    return code < 0x100;
}
