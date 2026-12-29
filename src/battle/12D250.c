#include "common.h"
#include "btl_unit.h"

typedef struct {
    s32 state;
    s32 flags;
    f32 time;
    void *data;
} Unk16E9D8;

typedef struct {
    s32 id;
    u8 pad4[0xBC];
    s32 unkC0;
    u8 padC4[4];
    f32 unkC8;
} Unk12D250;

extern Unk16E9D8 fxCastAuras[];

void FxCastRingUpdate(Unk12D250 *p) {
    Unk16E9D8 *s = &fxCastAuras[p->id];

    switch (s->flags & 0xFF) {
    case 0:
        s->time = 0.0f;
        s->flags++;
    case 1:
        if (p->unkC8 > 0.5f) {
            s->time += 0.015625f;
        } else {
            s->time += 0.025f;
        }
        if (s->time > 1.0f) {
            if (s->flags >= 0x100) {
                s->state = 0;
            } else {
                s->time -= 1.0f;
            }
        }
        break;
    }
    if (p->unkC0 >= 2 && p->unkC8 != 0.0f && btlPhase == 0x80) {
        return;
    }
    s->flags |= 0x100;
}
