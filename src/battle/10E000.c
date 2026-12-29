#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0[4];
    f32 height;
    s32 unk14[3];
} Unk10E000;

void BtlDrawSprite2DAspect(Unk10E000 *p, s32 arg1, s32 arg2) {
    Unk10E000 copy = *p;

    copy.height *= 0.91f;
    (*(void (**)(Unk10E000 *, s32, s32))njDrawSprite2DSlot)(&copy, arg1, arg2);
    NO_TAIL_CALL();
}
