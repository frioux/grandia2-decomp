/* score 925 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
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
} S248580;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x30];
} S239F20;
typedef struct  {
    u8 pad0[0x44];
    s32 unk44;
} S239840;
typedef struct  {
    s32 unk0;
    u8 pad4[0x34];
} S20B870Slot;
typedef struct  {
    s32 count;
    S20B870Slot slots[16];
} S23A8EC;
extern S248580 D_00248580[];
extern S239F20 D_00239F20[];
extern S239840 gParty;
extern S23A8EC *gFieldPartyModels;
extern u8 *D_00238AA0;
extern u8 *D_00248570;
extern u8 *D_00248578;
extern u8 *D_00248724;
extern void *FieldStaticAlloc32();
extern s32 ChrTrailReset();
extern s32 MdlPoolSelect(S239F20 *);
extern s32 MdlPoolLayout(u8 *, u8 *);

void func_0020B870(void) {
    S23A8EC *table;
    S248580 *e;
    u8 *buf;
    s32 i;
    table = FieldStaticAlloc32(0x800);
    gFieldPartyModels = table;
    table->count = 16;
    for (i = 0; i < 16; i++) {
        table->slots[i].unk0 = -0x1;
    }
    buf = FieldStaticAlloc32(0xB3C00);
    e = D_00248580;
    e->unk0 = 0;
    e->unk4 = buf;
    e->unk8 = buf;
    D_00248570 = buf;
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
    D_00238AA0 = FieldStaticAlloc32(0x2600, buf);
    gParty.unk44 = ChrTrailReset(D_00238AA0);
    for (i = 0; i < 5; i++) {
        D_00239F20[i].unk0 = 2;
        D_00239F20[i].unk4 = 4;
        D_00239F20[i].unk8 = 0x50;
        D_00239F20[i].unkC = 0x50;
        D_00239F20[i].unk10 = 0x64;
        D_00239F20[i].unk14 = 0xA;
        MdlPoolSelect(&D_00239F20[i]);
        e = &D_00248580[i];
        MdlPoolLayout(e->unk10, e->unk18);
    }
    D_00248724 = FieldStaticAlloc32(0x22000);
}
