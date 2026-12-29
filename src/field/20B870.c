#include "common.h"

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    u8 *unk4;
    u8 *unk8;
    u8 *unkC;
    u8 *unk10;
    u8 *unk14;
    u8 *unk18;
} ModelArena;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x30];
} ModelPool;
typedef struct {
    u8 pad0[0x44];
    void *unk44;
} Party;
typedef struct {
    s32 unk0;
    u8 pad4[0x34];
} TrailSlot;
typedef struct {
    s32 count;
    TrailSlot slots[16];
} TrailTable;
extern ModelArena gFieldPartyModelSlots[];
extern ModelPool gFieldPartyModelPools[];
extern Party gParty;
extern TrailTable *gFieldPartyModels;
extern u8 *gPartyTrailBuffer;
extern u8 *gFieldPartyModelBuffer;
extern u8 *gFieldPartyModelBufferEnd;
extern u8 *gFieldPartyTexBuffer;
extern void *FieldStaticAlloc32(s32);
extern void ChrTrailReset(void *, s32);
extern s32 MdlPoolSelect(ModelPool *);
extern s32 MdlPoolLayout(u8 *, u8 *);

void FieldPartyModelsMemInit(void) {
    ModelArena *e;
    u8 *buf;
    s32 i;
    gFieldPartyModels = FieldStaticAlloc32(0x800);
    gFieldPartyModels->count = 16;
    for (i = 0; i < 16; i++) {
        gFieldPartyModels->slots[i].unk0 = 0;
    }
    buf = FieldStaticAlloc32(0xB3C00);
    gFieldPartyModelBuffer = buf;
    e = gFieldPartyModelSlots;
    e->unk0 = 0;
    e->unk4 = buf;
    e->unk8 = buf;
    buf += 0x24000;
    e->unk1 = 0;
    e->unkC = buf;
    e->unk10 = buf;
    e->unk14 = buf;
    buf += 0x4000;
    e->unk2 = 0;
    e->unk18 = buf;
    e->unk3 = 0;
    e++;
    e->unk4 = buf;
    e->unk8 = buf;
    buf += 0x24000;
    e->unkC = buf;
    e->unk10 = buf;
    e->unk14 = buf;
    buf += 0x4000;
    e->unk1 = 0;
    e->unk18 = buf;
    e->unk2 = 0;
    e->unk3 = 0;
    e->unk0 = 0;
    for (i = 2; i < 5; i++) {
        gFieldPartyModelSlots[i].unk4 = buf;
        gFieldPartyModelSlots[i].unk8 = buf;
        buf += 0x1D400;
        gFieldPartyModelSlots[i].unk0 = 0;
        gFieldPartyModelSlots[i].unkC = buf;
        gFieldPartyModelSlots[i].unk10 = buf;
        gFieldPartyModelSlots[i].unk14 = buf;
        buf += 0x4000;
        gFieldPartyModelSlots[i].unk1 = 0;
        gFieldPartyModelSlots[i].unk3 = 0;
        gFieldPartyModelSlots[i].unk18 = buf;
    }
    gFieldPartyModelBufferEnd = gFieldPartyModelBuffer + 0xB3C00;
    gPartyTrailBuffer = FieldStaticAlloc32(0x2600);
    ChrTrailReset(gPartyTrailBuffer, 300);
    gParty.unk44 = gPartyTrailBuffer;
    for (i = 0; i < 5; i++) {
        ModelArena *e = &gFieldPartyModelSlots[i];
        ModelPool *pool = &gFieldPartyModelPools[i];
        pool->unk0 = 2;
        pool->unk4 = 4;
        pool->unk8 = 0x50;
        pool->unkC = 0x50;
        pool->unk10 = 0x64;
        pool->unk14 = 0xA;
        MdlPoolSelect(pool);
        MdlPoolLayout(e->unk10, e->unk18);
    }
    gFieldPartyTexBuffer = FieldStaticAlloc32(0x22000);
}
