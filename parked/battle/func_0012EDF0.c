/* Parked: score 255 (permuter). The disc keeps the trail pointer in other
 * registers and loads the motion earlier. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    Vec position;
    Vec rotation;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    f32 frame;
    s32 motion;
} Sample;
typedef struct  {
    Sample *samples;
    s32 size;
    s32 head;
    s32 count;
    s32 full;
} Trail;
typedef struct  {
    u8 unk0[0x28];
    s32 motion;
    u8 unk2C[0xC];
    f32 frame;
    u8 unk3C[0x44];
    Vec position;
    u8 unk8C[0x18];
    s32 unkA4;
    s32 unkA8;
    s32 unkAC;
    u8 unkB0[4];
    Vec rotation;
} Object;
extern Trail *D_00165DA0;

void func_0012EDF0(Object *object) {
    Trail *new_var2;
    Sample *sample;
    int new_var;
    new_var2 = D_00165DA0;
    if ((++D_00165DA0->head) >= D_00165DA0->size) {
        new_var = 0;
        D_00165DA0->head = new_var;
    }
    sample = &new_var2->samples[new_var2->head];
    sample->position = object->position;
    sample->rotation = object->rotation;
    sample->unk18 = object->unkA4;
    sample->motion = object->motion;
    sample->unk1C = object->unkA8;
    sample->frame = object->frame;
    sample->unk20 = object->unkAC;
    if ((new_var2->full == 0) && (new_var2->head & 1)) {
        if ((++new_var2->count) >= (new_var2->size - 1)) {
            new_var2->full = 1;
        }
    }
}
