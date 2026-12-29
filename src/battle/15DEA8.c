#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern u8 *PackEntry(s32 *pack, s32 i);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BtlTexListLoadPack(s32 *pack, void *textures);
extern u32 *btlMagicCircleModel;
extern void *btlMagicCircleTextures;
extern u32 *btlMagicCircleOuterModel;

void UnitEffectAssetsLoad(s32 *pack) {
    u8 *stream;
    void *textures;

    stream = PackEntry(pack, 5);
    btlMagicCircleTextures = BtlChunkUnpackAlloc(&stream);
    btlMagicCircleModel = BtlChunkUnpackAlloc(&stream);
    *btlMagicCircleModel &= ~7;
    stream = PackEntry(pack, 6);
    btlMagicCircleOuterModel = BtlChunkUnpackAlloc(&stream);
    textures = btlMagicCircleTextures;
    *btlMagicCircleOuterModel &= ~7;
    BtlTexListLoadPack(pack, textures);
}
