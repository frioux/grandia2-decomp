#include "common.h"

extern s32 btlStartMode;
extern void *btlWorkBuffer;

typedef struct {
    u8 pad0[0xB8];
    s32 *main;
    s32 *lists[64];
} Given131490;
extern Given131490 *btlHandoff[];
extern s32 *btlDropItemTexList;
extern u32 *btlDropItemModels[64];
extern s32 ArchiveRead(s32, s32, void *);
extern void *PackEntry(void *, s32);
extern u32 *BtlChunkUnpackAlloc();
extern void BtlTexListLoadPack(void *, u32 *);

/* Loads the effect textures (archive 2, file 14), or takes the copies already in memory. */
void BtlDropItemModelsLoad(void) {
    void *entry;
    u32 *list;
    u32 *shared;
    s32 i;
    s32 j;
    if (btlStartMode == 0) {
        if (ArchiveRead(2, 0xE, btlWorkBuffer) != 0) {
            entry = PackEntry(btlWorkBuffer, 1);
            btlDropItemTexList = (s32 *)BtlChunkUnpackAlloc(&entry);
            shared = BtlChunkUnpackAlloc(&entry);
            btlDropItemModels[0] = (s32 *)shared;
            *shared &= 0xFFFFFFF8;
            for (i = 1; i < 0x40; i++) {
                entry = PackEntry(btlWorkBuffer, i);
                if (entry != btlWorkBuffer) {
                    list = BtlChunkUnpackAlloc(&entry);
                    btlDropItemModels[i] = (s32 *)list;
                    *list &= 0xFFFFFFF8;
                } else {
                    btlDropItemModels[i] = btlDropItemModels[0];
                }
            }
            BtlTexListLoadPack(btlWorkBuffer, (u32 *)btlDropItemTexList);
        }
    } else {
        btlDropItemTexList = btlHandoff[0]->main;
        for (j = 0; j < 0x40; j++) {
            btlDropItemModels[j] = btlHandoff[0]->lists[j];
            if (btlHandoff[0]->lists[j] == 0) {
                btlDropItemModels[j] = btlHandoff[0]->lists[1];
            }
            *btlDropItemModels[j] &= 0xFFFFFFF8;
        }
    }
}
