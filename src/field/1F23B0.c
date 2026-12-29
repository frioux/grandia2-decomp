#include "common.h"
#include "slots.h"

f32 OccRandSpread(f32 fparg0) {
    return (((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) - 0.5f) * (2.0f * fparg0);
}
