#include "common.h"
#include "slots.h"

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

typedef struct {
    TexCoord *coords;
    s32 unk4;
    s32 unk8;
    u32 count;
} CoordList;

void BtlDrawTriangle2DAspect(CoordList *list, s32 arg1, s32 arg2) {
    TexCoord *c = list->coords;
    u32 n = list->count;
    u32 i;

    for (i = 0; i < n; i++) {
        c->v *= 0.91f;
        c++;
    }
    (*(void (**)(CoordList *, s32, s32))njDrawTriangle2DSlot)(list, arg1, arg2);
    NO_TAIL_CALL();
}
