#include "common.h"

typedef struct Step {
    u16 unk0;
    u16 frames;
    u8 pad4[0xC];
    s32 loop;
    s32 end;
    s32 pos;
    s16 wait;
} Step;

typedef struct Player {
    s16 busy;
    u8 pad2[0x14];
    u16 flags;
    u8 pad18[8];
    Step step;
} Player;

void *FldObjGet(s32);
s32 ChrModelSwapTexture(void *, s32, s32);

void OccTexAnimForward(Player *p) {
    Step *s = &p->step;
    void *m = FldObjGet(*(s16 *)s);

    if (s->wait > 0) {
        s->wait--;
        p->busy = 1;
    } else if ((u32)s->pos < (u32)s->end) {
        s->wait = s->frames;
        ChrModelSwapTexture(m, s->pos, s->pos + 1);
        p->busy = 1;
        s->pos++;
    } else if (s->pos == s->end && !(p->flags & 0x40)) {
        s->wait = s->frames;
        ChrModelSwapTexture(m, s->pos, s->loop);
        p->busy = 1;
        s->pos = s->loop;
    } else {
        p->busy = 0;
    }
}
