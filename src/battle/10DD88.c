#include "common.h"
#include "slots.h"

typedef struct {
    f32 m[29];
} Unk0010DD88;

void func_0010DD88(Unk0010DD88 *src) {
    Unk0010DD88 copy = *src;

    copy.m[12] *= 0.91f;
    copy.m[14] *= 0.91f;
    copy.m[6] *= 0.91f;
    copy.m[17] *= 0.91f;
    (*(void (**)(Unk0010DD88 *))func_00258A78Slot)(&copy);
    NO_TAIL_CALL();
}
