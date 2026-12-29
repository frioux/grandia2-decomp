/* Parked: score 60. Loads an actor's battle model; one record load is a slot later. */
#include "common.h"

typedef struct  {
    void *unk0;
    void *unk4;
    s32 unk8;
    u32 **textures;
    s32 state;
} LoadWork;
typedef struct  {
    u8 unk0[0x118];
    LoadWork *work;
    s32 unk11C;
    s32 *record;
} BattleObject;
extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern u8 *PackEntry(s32 *pack, s32 i);
extern void *PackEntryCopy(s32 *pack, s32 i);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BattleFree(void *block);
extern void BtlTexListLoadPack(s32 *pack, void *textures);
extern s32 *btlReadBuffer[];
extern void *D_001661A8;

void func_0014FCA0(BattleObject *object) {
    LoadWork *work = object->work;
    s32 *record = object->record;
    u8 *stream;
    u8 *next;
    u32 **textures;
    short new_var;
    u32 *p;
    s32 *pack;
    switch (work->state) {
        case 1:
            new_var = 0;
            if (ArchiveReadAsync(4, (((*record) - 1) * 16) | 2, 0) != 0) {
            stream = PackEntry(btlReadBuffer[0], 0);
            work->unk0 = BtlChunkUnpackAlloc(&stream);
            work->unk4 = PackEntryCopy(btlReadBuffer[0], 1);
            do {
            }
            while (new_var);
            D_001661A8 = 0;
            if ((*record) == 3) {
                work->state++;
            } else {
                BattleFree(btlReadBuffer[0]);
                work->state = 0;
            }
        }
            break;
        case 2:
            textures = work->textures;
            next = PackEntry(btlReadBuffer[0], 2);
            D_001661A8 = BtlChunkUnpackAlloc(&next);
            p = BtlChunkUnpackAlloc(&next);
            textures[0] = p;
            pack = btlReadBuffer[0];
            *p &= ~7;
            next = PackEntry(pack, 3);
            textures[1] = BtlChunkUnpackAlloc(&next);
            BtlTexListLoadPack(btlReadBuffer[0], D_001661A8);
            BattleFree(btlReadBuffer[0]);
            work->state = 0;
            break;
    }
}
