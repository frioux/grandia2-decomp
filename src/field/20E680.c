#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Layout;
extern Layout gFldTreasurePool;
extern void MdlPoolSelect(Layout *);
extern s32 MdlPoolLayout();

s32 FldTreasurePoolInit(s32 base) {
    MdlPoolSelect(&gFldTreasurePool);
    gFldTreasurePool.unk0 = 0x46;
    gFldTreasurePool.unk4 = 0x80;
    gFldTreasurePool.unk8 = 0x100;
    gFldTreasurePool.unkC = 0x190;
    gFldTreasurePool.unk10 = 0x50;
    gFldTreasurePool.unk14 = 0x64;
    return MdlPoolLayout(base, base + 0xC000);
}
