#include "common.h"
#include "btl_actor.h"

typedef struct {
    void *model;
    void *motion;
    void *data;
    s32 pending;
} LoadWork;
extern void *btlReadBuffer;
extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern void *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *BtlChunkUnpackAlloc(void *);
extern void BattleFree(void *);

void EnemyCastMotionLoad(Actor *actor) {
    LoadWork *load = ((LoadWork *)actor->work);
    s32 *id = ((s32 *)actor->data);
    void *entry;
    if (load->pending != 1) {
        return;
    }
    if (ArchiveReadAsync(5, (*id - (*id < 0x33 ? 1 : 0x15)) * 5 + 2, 0) == 0) {
        return;
    }
    entry = PackEntry(btlReadBuffer, 0);
    load->model = BtlChunkUnpackAlloc(&entry);
    entry = PackEntry(btlReadBuffer, 2);
    if (entry != btlReadBuffer) {
        load->motion = BtlChunkUnpackAlloc(&entry);
    } else {
        load->motion = NULL;
    }
    load->data = PackEntryCopy(btlReadBuffer, 1);
    BattleFree(btlReadBuffer);
    load->pending = 0;
}
