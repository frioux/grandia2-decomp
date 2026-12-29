#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x1C];
    u16 unk1C;
    u8 pad1E[0x49];
    u8 status;
    u8 pad68[4];
} Member1C7DE8;
typedef struct {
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
typedef struct {
    u16 flags;
    u16 unk2;
    u8 pad4[0xC];
    Stats1C7DE8 stats[1];
} Pack1C7DE8;
typedef struct {
    s32 v0;
    s32 v4;
    s32 v8;
    s32 vC[6];
    u16 unk24;
    u8 pad26[2];
} Delta1C7DE8;
extern Member1C7DE8 *gMembers;
extern Pack1C7DE8 *gMenuPartyChanges;
extern void MemberRecalcStats(Member1C7DE8 *member, s32 slot, s32 item, s32 arg3, s32 mode);

/* works out a party member's stats with a list of changes, keeping them for the menu */
void ItemEffectAddToMember(s32 index, u16 *d) {
    Member1C7DE8 copy;
    Member1C7DE8 *member = gMembers;
    Stats1C7DE8 *stats;

    member += index;
    stats = &gMenuPartyChanges->stats[index];
    (*((s32(**)(Member1C7DE8 *, Member1C7DE8 *, s32))memcpySlot))(&copy, member, sizeof(Member1C7DE8));
    MemberRecalcStats(&copy, 0, 0, 0, 3);
    gMenuPartyChanges->flags |= 1 << index;
    stats->unk0 = d[0];
    stats->unk2 = d[2];
    stats->unk4 = d[4];
    if (!(member->status & 0x80)) {
        stats->unk6 += d[1];
        stats->unk8 += d[3];
        stats->unkA += d[5];
    } else if (((u8 *)d)[0x20] & 0x80) {
        stats->unk6 = copy.unk1C;
    }
    stats->unkC = d[6];
    stats->unkE = d[7];
    stats->unk10 = d[8];
    stats->unk12 = d[9];
    stats->unk14 = d[10];
    stats->unk16 = d[11];
    member->status &= ~((u8 *)d)[0x20];
}
