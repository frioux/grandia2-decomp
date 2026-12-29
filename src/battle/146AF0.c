#include "common.h"

typedef struct {
    s32 kind;
    u8 unk4[0x24];
    void *unk28[5];
    void *unk3C[5];
    void *unk50[5];
} Enemy;

extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern u8 *PackEntry(s32 *pack, s32 i);
extern void *PackEntryCopy(s32 *pack, s32 i);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern s32 *btlWorkBuffer;

s32 BtlEnemyMotionsLoadAsync(Enemy *enemy) {
    u8 *stream;
    s32 archive;
    s32 entry;
    s32 i;

    if (enemy->kind < 100) {
        if (enemy->kind < 0x33) {
            archive = 5;
            entry = (enemy->kind - 1) * 5 + 1;
        } else {
            archive = 5;
            entry = (enemy->kind - 0x15) * 5 + 1;
        }
    } else if (enemy->kind < 0x6F) {
        archive = 5;
        entry = enemy->kind * 8 - 0x1FB;
    } else {
        archive = 6;
        entry = (enemy->kind - 0x6F) * 2 + 1;
    }
    if (ArchiveReadAsync(archive, entry, btlWorkBuffer) != 0) {
        i = 2;
        if ((u32)(enemy->kind - 0x6F) <= 3) {
            i = 1;
        }
        for (; i < 5; i++) {
            stream = PackEntry(btlWorkBuffer, i);
            if (stream != (u8 *)btlWorkBuffer) {
                enemy->unk28[i] = BtlChunkUnpackAlloc(&stream);
            } else {
                enemy->unk28[i] = enemy->unk28[0];
            }
            stream = PackEntry(btlWorkBuffer, i + 5);
            if (stream != (u8 *)btlWorkBuffer) {
                enemy->unk3C[i] = BtlChunkUnpackAlloc(&stream);
            } else {
                enemy->unk3C[i] = 0;
            }
            enemy->unk50[i] = PackEntryCopy(btlWorkBuffer, i + 10);
        }
        return 1;
    }
    return 0;
}
