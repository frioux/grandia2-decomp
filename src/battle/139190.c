#include "common.h"
#include "battle.h"

extern u8 *PackEntry(s32 *pack, s32 i);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BtlTexListLoadPack(s32 *pack, void *textures);
extern u32 *D_001703A4;
extern u32 *btlTargetAllyModel;
extern void *btlTargetAllyTextures;
extern u32 *btlTargetEnemyModel;
extern void *btlTargetEnemyTextures;
extern u32 *D_001703B8;

void BtlTargetMenuLoad(s32 *pack) {
    u8 *stream;
    void *textures;

    stream = PackEntry(pack, 0);
    D_001703A4 = BtlChunkUnpackAlloc(&stream);
    stream = PackEntry(pack, 1);
    btlTargetAllyTextures = BtlChunkUnpackAlloc(&stream);
    btlTargetAllyModel = BtlChunkUnpackAlloc(&stream);
    *btlTargetAllyModel &= ~7;
    stream = PackEntry(pack, 2);
    btlTargetEnemyTextures = BtlChunkUnpackAlloc(&stream);
    btlTargetEnemyModel = BtlChunkUnpackAlloc(&stream);
    *btlTargetEnemyModel &= ~7;
    stream = PackEntry(pack, 11);
    D_001703B8 = BtlChunkUnpackAlloc(&stream);
    textures = btlTargetAllyTextures;
    *D_001703B8 &= ~7;
    BtlTexListLoadPack(pack, textures);
    BtlTexListLoadPack(pack, btlTargetEnemyTextures);
}
