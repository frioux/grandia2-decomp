#include "common.h"
#include "slots.h"

f32 FieldInvSqrt(void) {
    return 1.0f / (*(f32 (**)())sqrtfSlot)();
}
