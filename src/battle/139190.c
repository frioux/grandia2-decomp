#include "common.h"
#include "battle.h"

extern u8 *PackEntry(s32 *pack, s32 i);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BtlTexListLoadPack(s32 *pack, void *textures);
extern u32 *D_001703A4;
extern u32 *D_001703A8;
extern void *D_001703AC;
extern u32 *D_001703B0;
extern void *D_001703B4;
extern u32 *D_001703B8;

void BtlTargetMenuLoad(s32 *pack) {
    u8 *stream;
    void *textures;

    stream = PackEntry(pack, 0);
    D_001703A4 = BtlChunkUnpackAlloc(&stream);
    stream = PackEntry(pack, 1);
    D_001703AC = BtlChunkUnpackAlloc(&stream);
    D_001703A8 = BtlChunkUnpackAlloc(&stream);
    *D_001703A8 &= ~7;
    stream = PackEntry(pack, 2);
    D_001703B4 = BtlChunkUnpackAlloc(&stream);
    D_001703B0 = BtlChunkUnpackAlloc(&stream);
    *D_001703B0 &= ~7;
    stream = PackEntry(pack, 11);
    D_001703B8 = BtlChunkUnpackAlloc(&stream);
    textures = D_001703AC;
    *D_001703B8 &= ~7;
    BtlTexListLoadPack(pack, textures);
    BtlTexListLoadPack(pack, D_001703B4);
}
