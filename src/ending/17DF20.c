#include "common.h"
#include "slots.h"

f32 InvSqrt(void) {
    return 1.0f / (*(f32 (**)(void))sqrtfSlot)();
}
