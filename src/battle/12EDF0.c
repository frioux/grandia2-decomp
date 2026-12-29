#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct {
    Vec position;
    Vec rotation;
    s32 angle[3];
    f32 frame;
    void *motion;
} Sample;
typedef struct {
    Sample *samples;
    s32 size;
    s32 head;
    s32 count;
    s32 full;
} Trail;
typedef struct {
    u8 unk0[0x28];
    void *motion;
    u8 unk2C[0xC];
    f32 frame;
    u8 unk3C[0x44];
    Vec position;
    u8 unk8C[0x18];
    s32 angle[3];
    u8 unkB0[4];
    Vec rotation;
} Object;
extern Trail *fxAfterimage[];

/* Records where an object is now in the trail behind it. */
void FxAfterimageUpdate(Object *object) {
    Trail *trail = fxAfterimage[0];
    Sample *sample;

    if (++trail->head >= trail->size) {
        trail->head = 0;
    }
    sample = &trail->samples[trail->head];
    sample->position = object->position;
    sample->rotation = object->rotation;
    sample->angle[0] = object->angle[0];
    sample->motion = object->motion;
    sample->angle[1] = object->angle[1];
    sample->frame = object->frame;
    sample->angle[2] = object->angle[2];
    if (trail->full == 0 && (trail->head & 1)) {
        if (++trail->count >= trail->size - 1) {
            trail->full = 1;
        }
    }
}
