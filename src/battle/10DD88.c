#include "common.h"
#include "slots.h"

typedef struct {
    f32 m[29];
} Unk0010DD88;

void BtlDrawScrollAspect(Unk0010DD88 *src) {
    Unk0010DD88 copy = *src;

    copy.m[12] *= 0.91f;
    copy.m[14] *= 0.91f;
    copy.m[6] *= 0.91f;
    copy.m[17] *= 0.91f;
    (*(void (**)(Unk0010DD88 *))njDrawScrollSlot)(&copy);
    NO_TAIL_CALL();
}
