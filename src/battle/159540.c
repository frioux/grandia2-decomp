#include "common.h"

typedef struct {
    void *model;
    void *motion;
    void *data;
    s32 pending;
} LoadWork;
typedef struct {
    u8 pad0[0x118];
    LoadWork *load;
    u8 pad11C[4];
    s32 *id;
} Actor;
extern void *btlReadBuffer;
extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern void *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *BtlChunkUnpackAlloc(void *);
extern void BattleFree(void *);

void EnemyCastMotionLoad(Actor *actor) {
    LoadWork *load = actor->load;
    s32 *id = actor->id;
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
