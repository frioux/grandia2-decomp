#include "common.h"

typedef struct {
    u32 flags;
    u8 pad4[0x28];
    u32 *unk2C;
} Unk10F748;

extern void *PackEntry(void *, s32);
extern Unk10F748 *BtlChunkUnpackAlloc(void **);
extern void BtlTexListLoadPack(void *, Unk10F748 *);
extern Unk10F748 *fxHitRingModel[], *fxHitRingTexList, *fxHitFlashModel, *fxHitFlashTexList;

void FxHitLoad(void *pack) {
    void *data;
    Unk10F748 *p;
    data = PackEntry(pack, 3);
    fxHitRingTexList = BtlChunkUnpackAlloc(&data);
    fxHitRingModel[0] = (p = BtlChunkUnpackAlloc(&data));
    p->flags &= ~7;
    *p->unk2C &= ~7;
    data = PackEntry(pack, 4);
    fxHitFlashTexList = BtlChunkUnpackAlloc(&data);
    fxHitFlashModel = (p = BtlChunkUnpackAlloc(&data));
    p->flags &= ~7;
    BtlTexListLoadPack(pack, fxHitRingTexList);
    BtlTexListLoadPack(pack, fxHitFlashTexList);
}
