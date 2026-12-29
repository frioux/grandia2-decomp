#include "common.h"
#include "field_obj.h"
#include "field_obj.h"
#include "field_obj.h"

void ObjSetMotionNumber(FieldModel *model, s16 motion) {
    model->motion = motion;
}

f32 ObjGetMotionFrame(FieldModel *model) {
    return model->frame;
}

void ObjSetMotionFrame(FieldModel *model, f32 frame) {
    model->frame = frame;
}

typedef struct {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
    s16 key;
    u8 pad3A[6];
    f32 frame;
} Item;

typedef struct {
    u32 a;
    u32 size;
} Found;

Found *ChrModelGetMotion(void *item, s16 key);

/* Keeps the animation frame inside its motion. */
void ObjMotionHoldEnd(Item *item) {
    Found *f = ChrModelGetMotion(item, item->key);
    f32 end;

    if (f != 0) {
        if (item->flags & 0x800) {
            end = item->frame + 2.0f;
            if (f->size <= end) {
                item->frame = f->size - 2.0f;
            }
        } else {
            end = item->frame + 1.0f;
            if (f->size <= end) {
                item->frame = f->size - 1.0f;
            }
        }
    }
}
