#include "common.h"

typedef struct {
    u16 name[9];
    u8 level;
    u8 unk13;
    s32 exp;
    s32 toNext;
    u16 hp;
    u16 hpCur;
    u16 mp;
    u16 mpCur;
    u16 sp;
    u16 spCur;
    u16 stat[6];
    u8 unk34[0x18];
    u8 unk4C;
    u8 equipped[6];
    u8 slot[6];
    u8 unk59;
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E;
    u8 unk5F[8];
    u8 unk67;
    u8 unk68;
    u8 unk69[3];
} Member;

/* what a member has at one level */
typedef struct {
    s32 exp;
    u16 hp;
    u16 mp;
    u16 sp;
    u16 stat[6];
    u8 unk16;
    u8 unk17;
} Level;

typedef struct {
    s32 exp;
    s16 bonus[6];
    u8 unk10[0x40];
} Saved;

typedef struct {
    u16 name[9];
} Name;

extern Name gMemberNameDefaults[];
/* matching quirk: gcse numbers symbols by a hash of their names, so the label decides the registers */
extern s8 gDebugEnabled __asm__("gDebugEnabled+0");
extern Saved *gMemberStartTable;
extern Member *gMembers;
extern Level *gMemberLevelTable;
extern s32 gFieldProgramArg;
extern s32 FieldIniExpGet(void);
extern Member *MemberEquip(Member *member, s8 stat, s16 amount, s32 arg3);

/* rebuilds the members' records from what the save keeps of them */
void MenuCommitPartyChanges(void) {
    Member *member;
    Saved *saved;
    Level *level = gMemberLevelTable;
    s32 i;
    s32 j;
    s32 exp;

    for (i = 0, member = gMembers, saved = gMemberStartTable; i < 13; saved++, i++, member++) {
        exp = saved->exp;
        {
            u16 *name = gMemberNameDefaults[i].name;

            for (j = 0; j < 9; j++) {
                member->name[j] = name[j];
            }
        }
        level = gMemberLevelTable;
        if (i < 7) {
            level += i * 99;
        }
        member->exp = exp;
        if (gDebugEnabled == 1 && !(gFieldProgramArg & 0x10)) {
            member->exp += FieldIniExpGet();
        }
        exp = member->exp;
        if (exp > 9999998) {
            member->exp = 9999999;
            exp = 9999999;
        }
        member->hp = level->hp;
        member->mp = level->mp;
        member->sp = level->sp;
        member->stat[0] = level->stat[0];
        member->stat[1] = level->stat[1];
        member->stat[2] = level->stat[2];
        member->stat[3] = level->stat[3];
        member->stat[4] = level->stat[4];
        member->stat[5] = level->stat[5];
        member->unk4C = level->unk16;
        member->level = 1;
        level++;
        j = 0;
        do {
            if (member->exp < level->exp) {
                break;
            }
            member->level++;
            member->hp += level->hp;
            member->mp += level->mp;
            member->sp += level->sp;
            member->stat[0] += level->stat[0];
            member->stat[1] += level->stat[1];
            member->stat[2] += level->stat[2];
            member->stat[3] += level->stat[3];
            member->stat[4] += level->stat[4];
            member->stat[5] += level->stat[5];
            member->unk4C += level->unk16;
            level++;
        } while (++j < 98);
        member->hpCur = member->hp;
        member->mpCur = member->mp;
        member->spCur = member->sp;
        member->toNext = level->exp - member->exp;
        member->unk59 = 0;
        member->unk5D = 0;
        member->unk5A = 0;
        member->unk5B = 0;
        member->unk5C = 0;
        member->unk5E = 0;
        member->unk67 = 0;
        member->unk68 = 0;
        for (j = 0; j < 6; j++) {
            switch ((u32)j) {
            case 0:
                member = MemberEquip(member, j, saved->bonus[0], 2);
                break;
            case 1:
                member = MemberEquip(member, j, saved->bonus[1], 2);
                break;
            case 2:
                member = MemberEquip(member, j, saved->bonus[2], 2);
                break;
            case 3:
                member = MemberEquip(member, j, saved->bonus[3], 2);
                break;
            case 4:
                member = MemberEquip(member, j, saved->bonus[4], 2);
                break;
            case 5:
                member = MemberEquip(member, j, saved->bonus[5], 2);
                break;
            }
        }
        for (j = 0; j < 6; j++) {
            member->equipped[j] = 0;
            member->slot[j] = 0;
        }
    }
}
