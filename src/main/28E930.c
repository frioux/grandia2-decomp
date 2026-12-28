/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

volatile unsigned int _sceMpegBsShowBits(u64 *arg0, s32 arg1) {
    return (((((u64) (*arg0)) >> (0x40 - arg1)) << 0x20) >> 0x20);
}
