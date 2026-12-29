#include "common.h"
#include "btl_actor.h"
#include "battle.h"

/* A battle object as far as its loading routines use it. */

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 move;
    s32 state;
} LoadWork;

extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);

static inline s32 PartyEntry(s32 character, s32 i) {
    return (character - 1) * 16 + i;
}

void PartyItemWeaponLoad(Actor *object) {
    LoadWork *work = object->work;
    s32 *record = ((s32 *)object->data);

    if (work->state == 1) {
        s32 extra = 5;

        if (ArchiveReadAsync(4, ((*record - 1) << 4) + (work->move + extra), 0) != 0) {
            work->state = 0;
        }
    }
}
