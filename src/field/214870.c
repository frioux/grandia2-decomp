#include "common.h"

f32 FieldInvSqrt(void) {
    return 1.0f / (*(f32 (**)())0x101994)();
}
