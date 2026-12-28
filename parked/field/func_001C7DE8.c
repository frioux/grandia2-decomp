/* Score 1450: 8 instructions longer than the disc. */
#include "common.h"

typedef struct  {
    u8 pad0[0x1C];
    u16 unk1C;
    u8 pad1E[0x49];
    u8 status;
    u8 pad68[4];
} Member1C7DE8;
typedef struct  {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u8 pad18[4];
} Stats1C7DE8;
typedef struct  {
    u16 flags;
    u16 unk2;
    u8 pad4[0xC];
    Stats1C7DE8 stats[1];
} Pack1C7DE8;
typedef struct  {
    s32 v0;
    s32 v4;
    s32 v8;
    s32 vC[6];
    u16 unk24;
    u8 pad26[2];
} Delta1C7DE8;
extern Member1C7DE8 *D_0023A360;
extern Pack1C7DE8 *D_0023A3A8;
extern void func_001C9288(Member1C7DE8 *member, s32 slot, s32 item, s32 arg3, s32 mode);

void func_001C7DE8(s32 index, u16 *d) {
    unsigned long long new_var2;
    Member1C7DE8 copy;
    u16 new_var3;
    u16 *new_var;
    Member1C7DE8 *member = D_0023A360;
    Stats1C7DE8 *stats = &D_0023A3A8->stats[index];
    member += index;
    (*((s32 (**)(Member1C7DE8 *, Member1C7DE8 *, s32)) 0x1019A0))(&copy, member, sizeof(Member1C7DE8));
    func_001C9288(&copy, 0, 0, 0, 3);
    new_var3 = copy.unk1C;
    D_0023A3A8->flags |= 1 << index;
    stats->unk0 = d[0];
    stats->unk2 = d[2];
    stats->unk4 = d[4];
    new_var2 = member->status & 0x80;
    if (!new_var2) {
        stats->unk6 += d[1];
        stats->unk8 += d[3];
        stats->unkA += d[5];
    }
    if (new_var2) {
        stats->unk6 = new_var3;
    }
    if (!new_var2) {
        stats->unk6 += d[1];
        stats->unk8 += d[3];
        stats->unkA += d[5];
    } else
        if (new_var2) {
        stats->unk6 = copy.unk1C;
    }
    stats->unkC = d[6];
    stats->unkE = d[7];
    stats->unk10 = d[8];
    stats->unk12 = d[9];
    stats->unk14 = d[10];
    stats->unk16 = (new_var = d)[11];
    member->status &= ~((u8 *) d)[0x20];
}
