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
extern ModelArena D_00248580[];
extern ModelPool D_00239F20[];
extern Party gParty;
extern TrailTable *D_0023A8EC;
extern u8 *D_00238AA0;
extern u8 *D_00248570;
extern u8 *D_00248578;
extern u8 *D_00248724;
extern void *FieldStaticAlloc32(s32);
extern void ChrTrailReset(void *, s32);
extern s32 MdlPoolSelect(ModelPool *);
extern s32 func_002094E0(u8 *, u8 *);

void func_0020B870(void) {
    ModelArena *e;
    u8 *buf;
    s32 i;
    D_0023A8EC = FieldStaticAlloc32(0x800);
    D_0023A8EC->count = 16;
    for (i = 0; i < 16; i++) {
        D_0023A8EC->slots[i].unk0 = 0;
    }
    buf = FieldStaticAlloc32(0xB3C00);
    D_00248570 = buf;
    e = D_00248580;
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
        D_00248580[i].unk4 = buf;
        D_00248580[i].unk8 = buf;
        buf += 0x1D400;
        D_00248580[i].unk0 = 0;
        D_00248580[i].unkC = buf;
        D_00248580[i].unk10 = buf;
        D_00248580[i].unk14 = buf;
        buf += 0x4000;
        D_00248580[i].unk1 = 0;
        D_00248580[i].unk3 = 0;
        D_00248580[i].unk18 = buf;
    }
    D_00248578 = D_00248570 + 0xB3C00;
    D_00238AA0 = FieldStaticAlloc32(0x2600);
    ChrTrailReset(D_00238AA0, 300);
    gParty.unk44 = D_00238AA0;
    for (i = 0; i < 5; i++) {
        ModelArena *e = &D_00248580[i];
        ModelPool *pool = &D_00239F20[i];
        pool->unk0 = 2;
        pool->unk4 = 4;
        pool->unk8 = 0x50;
        pool->unkC = 0x50;
        pool->unk10 = 0x64;
        pool->unk14 = 0xA;
        MdlPoolSelect(pool);
        func_002094E0(e->unk10, e->unk18);
    }
    D_00248724 = FieldStaticAlloc32(0x22000);
}
