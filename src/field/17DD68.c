#include "common.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad14[0x1E];
    u16 unk32;
    u8 pad34[4];
    s16 unk38;
    u8 pad3A[6];
    f32 unk40;
} PartyModel;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s8 unk4;
    s8 unk5;
    s16 unk6;
    s16 flags;
    s8 unkA;
    u8 padB[5];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    s32 angle;
    PartyModel *model;
    s32 unk28;
} PartyMember;

typedef struct {
    u8 pad0[2];
    s16 count;
} Party;

extern char *gDebugOffOn[];
extern s32 gDebugPartyCursor;
extern s32 gDebugPartyMapColl;
extern s32 gDebugPartyCursorLine;
extern s32 gDebugPartyMember;
extern s32 gDebugPartyMemberId;
extern s32 gDebugPartyAddMode;
extern s8 gFieldCollisionMode;
extern u8 gDebugDispFlags;
extern Party gParty;
extern char gDebugCollisionNoneText[];
extern char gDebugPartyAddText[];
extern char gDebugPartyRemoveText[];
extern char gDebugLineCursorMark[];

void EvtScnrFlagSet(s32 flag, s32 value);
PartyMember *PartyMemberGet(s32 index);
void MapCollSetFlags(s32 on);
void FieldMonsterContactSet(s32 on);
s32 FieldMonsterContactGet(void);
void PartyAddMember(s32 arg0);
void FieldPartyRemove(s32 arg0);

void DebugPartyPage(void) {
    char *names[3] = {gDebugCollisionNoneText, STR_0023CC60, STR_0023CC68};
    char *sides[2] = {gDebugPartyRemoveText, gDebugPartyAddText};
    PartyMember *member;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            gDebugPartyCursor--;
        }
        if (gFieldPad->pressed & 0x20) {
            gDebugPartyCursor++;
        }
        if (gDebugPartyCursor >= 8) {
            gDebugPartyCursor = 0;
        }
        if (gDebugPartyCursor < 0) {
            gDebugPartyCursor = 7;
        }
        switch (gDebugPartyCursor) {
        case 0:
            gDebugPartyCursorLine = 0;
            if (gFieldPad->pressed & 0xC0) {
                if (gDebugDispFlags & 1) {
                    gDebugDispFlags &= 0xFE;
                } else {
                    gDebugDispFlags |= 1;
                }
            }
            break;
        case 1: {
            u32 pressed = gFieldPad->pressed;
            s32 count;

            gDebugPartyCursorLine = 1;
            count = gParty.count;
            if (pressed & 0x40) {
                count--;
            }
            if (pressed & 0x80) {
                count++;
            }
            if (count <= 0) {
                count = 1;
            }
            if (count > 10) {
                count = 10;
            }
            gParty.count = count;
            break;
        }
        case 2: {
            s32 level = gFieldCollisionMode;
            s32 changed;

            gDebugPartyCursorLine = 2;
            changed = 0;
            if (gFieldPad->pressed & 0x40) {
                level--;
                changed = 1;
                if (level < 0) {
                    gFieldCollisionMode = 0;
                    level = 0;
                } else {
                    gFieldCollisionMode = level;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                level++;
                changed++;
                if (level >= 3) {
                    gFieldCollisionMode = 2;
                    level = 2;
                } else {
                    gFieldCollisionMode = level;
                }
            }
            if (changed) {
                member = PartyMemberGet(0);
                if (level == 0) {
                    member->flags &= ~4;
                } else {
                    member->flags |= 4;
                }
            }
            break;
        }
        case 3:
            gDebugPartyCursorLine = 5;
            if (gFieldPad->pressed & 0xC0) {
                gDebugPartyMapColl = ~gDebugPartyMapColl & 1;
                MapCollSetFlags(gDebugPartyMapColl);
            }
            break;
        case 4:
            gDebugPartyCursorLine = 6;
            if (gFieldPad->pressed & 0xC0) {
                FieldMonsterContactSet(~FieldMonsterContactGet() & 1);
            }
            break;
        case 5:
            gDebugPartyCursorLine = 7;
            if (gFieldPad->pressed & 0x40) {
                if (--gDebugPartyMember < 0) {
                    gDebugPartyMember = 0;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                if (++gDebugPartyMember >= gParty.count) {
                    gDebugPartyMember = gParty.count - 1;
                }
            }
            break;
        case 6:
            gDebugPartyCursorLine = 0x13;
            if (gFieldPad->pressed & 0x40) {
                gDebugPartyMemberId--;
            }
            if (gFieldPad->pressed & 0x80) {
                gDebugPartyMemberId++;
            }
            if (gDebugPartyMemberId <= 0) {
                gDebugPartyMemberId = 1;
            }
            if (gDebugPartyMemberId >= 8) {
                gDebugPartyMemberId = 7;
            }
            break;
        case 7:
            gDebugPartyCursorLine = 0x14;
            if (gFieldPad->pressed & 0xC0) {
                gDebugPartyAddMode = gDebugPartyAddMode == 0;
            }
            if (gFieldPad->pressed & 2) {
                if (gDebugPartyAddMode) {
                    PartyAddMember(gDebugPartyMemberId);
                    EvtScnrFlagSet((u16)(gDebugPartyMemberId + 0x7FF), 1);
                } else {
                    FieldPartyRemove(gDebugPartyMemberId);
                    EvtScnrFlagSet((u16)(gDebugPartyMemberId + 0x7FF), 0);
                }
            }
            break;
        default:
            gDebugPartyCursor = 0;
            gDebugPartyCursorLine = 0;
            break;
        }
    }
    member = PartyMemberGet(gDebugPartyMember);
    while (member == NULL) {
        member = PartyMemberGet(--gDebugPartyMember);
    }
    DebugPrintf(0xA0002, STR_0023CC88);
    DebugPuts((gDebugPartyCursorLine + 5) | 0x10000, gDebugLineCursorMark);
    DebugPrintf(0x20005, STR_0023CC90, gDebugOffOn[gDebugDispFlags & 1]);
    DebugPrintf(0x20006, STR_0023CCA0, gParty.count);
    DebugPrintf(0x20007, STR_0023CCB0, names[gFieldCollisionMode]);
    DebugPrintf(0x20008, STR_0023CCC0, member->model->x, member->model->y, member->model->z);
    DebugPrintf(0x20009, STR_0023CCE0, member->unk28);
    DebugPrintf(0x2000A, STR_0023CCF0, gDebugOffOn[gDebugPartyMapColl]);
    DebugPrintf(0x2000B, STR_0023CD08, gDebugOffOn[FieldMonsterContactGet()]);
    DebugPrintf(0x2000C, STR_0023CD18, gDebugPartyMember);
    DebugPrintf(0x2000D, STR_0023CD28, member->unk2);
    DebugPrintf(0x2000E, STR_0023CD38, member->unk6);
    DebugPrintf(0x2000F, STR_0023CD48, member->flags);
    DebugPrintf(0x20010, STR_0023CD58, member->unk10);
    DebugPrintf(0x160010, STR_0023CD68, member->unkA);
    DebugPrintf(0x20011, STR_0023CD70, member->unk14, member->unk18, member->unk1C);
    DebugPrintf(0x20012, STR_0023CD90, (f32)(member->angle * 360.0 / 65536.0));
    DebugPrintf(0x20013, STR_0023CDA0, member->unk4);
    {
        PartyModel *model = member->model;

        DebugPrintf(0x20014, STR_0023CDB0, model->unk38);
        DebugPrintf(0x110014, STR_0023CDC0, model->unk40);
        DebugPrintf(0x20015, STR_0023CDD0, model->unk32);
    }
    DebugPrintf(0x110015, STR_0023CDE0, member->unk5);
    DebugPuts(0x20017, STR_0023CDF0);
    DebugPrintf(0x20018, STR_0023CE00, gDebugPartyMemberId);
    DebugPrintf(0x20019, STR_0023CE10, sides[gDebugPartyAddMode]);
}
