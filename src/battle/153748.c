#include "common.h"
#include "btl_actor.h"
#include "battle.h"

/* A battle object as far as its loading routines use it. */

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
    s32 state;
} LoadWork;

extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern u8 *PackEntry(s32 *pack, s32 i);
extern void *PackEntryCopy(s32 *pack, s32 i);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BattleFree(void *block);
extern s32 *btlReadBuffer;

void PartyItemMotionLoad(Actor *object) {
    LoadWork *work = object->work;
    s32 *record = ((s32 *)object->data);
    u8 *stream;

    if (work->state == 1) {
        if (ArchiveReadAsync(4, (*record - 1) * 16 | 4, 0) != 0) {
            stream = PackEntry(btlReadBuffer, 0);
            work->unk0 = BtlChunkUnpackAlloc(&stream);
            work->unk4 = PackEntryCopy(btlReadBuffer, 1);
            BattleFree(btlReadBuffer);
            work->state = 0;
        }
    }
}
