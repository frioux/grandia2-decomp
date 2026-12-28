#include "common.h"
#include "slots.h"

/* the reciprocal of what the slot at 0x101994 returns */

f32 func_0015F878(void) {
    return 1.0f / (*(f32 (**)(void))sqrtfSlot)();
}
