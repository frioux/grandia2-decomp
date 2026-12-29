#include "common.h"
#include "field_gph.h"

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

extern Motion *ChrModelGetMotion(Animated *, s16);

f32 ObjMotionLastFrameTenantAiModel(Animated *item) {
    Motion *f = ChrModelGetMotion(item, item->motion);

    if (f == 0) {
        return -1.0f;
    }
    return f->frames - 2;
}
