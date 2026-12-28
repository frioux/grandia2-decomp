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
extern s32 D_00236630;
extern s32 D_00236634;
extern s32 D_0023663C;
extern s32 D_00236640;
extern s32 D_00236644;
extern s32 D_00236648;
extern s8 D_00239804;
extern u8 D_0023980C;
extern Party D_00239840;
extern char D_0023C0F8[];
extern char D_0023C100[];
extern char D_0023C108[];
extern char D_0023C168[];

void ScriptFlagSet(s32 flag, s32 value);
PartyMember *func_001CEE38(s32 index);
void func_001DBF20(s32 on);
void func_001F5AF0(s32 on);
s32 func_001F5B00(void);
void func_0020CF50(s32 arg0);
void func_0020D130(s32 arg0);

void DebugPartyPage(void) {
    char *names[3] = {D_0023C0F8, STR_0023CC60, STR_0023CC68};
    char *sides[2] = {D_0023C108, D_0023C100};
    PartyMember *member;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236630--;
        }
        if (gFieldPad->pressed & 0x20) {
            D_00236630++;
        }
        if (D_00236630 >= 8) {
            D_00236630 = 0;
        }
        if (D_00236630 < 0) {
            D_00236630 = 7;
        }
        switch (D_00236630) {
        case 0:
            D_0023663C = 0;
            if (gFieldPad->pressed & 0xC0) {
                if (D_0023980C & 1) {
                    D_0023980C &= 0xFE;
                } else {
                    D_0023980C |= 1;
                }
            }
            break;
        case 1: {
            u32 pressed = gFieldPad->pressed;
            s32 count;

            D_0023663C = 1;
            count = D_00239840.count;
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
            D_00239840.count = count;
            break;
        }
        case 2: {
            s32 level = D_00239804;
            s32 changed;

            D_0023663C = 2;
            changed = 0;
            if (gFieldPad->pressed & 0x40) {
                level--;
                changed = 1;
                if (level < 0) {
                    D_00239804 = 0;
                    level = 0;
                } else {
                    D_00239804 = level;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                level++;
                changed++;
                if (level >= 3) {
                    D_00239804 = 2;
                    level = 2;
                } else {
                    D_00239804 = level;
                }
            }
            if (changed) {
                member = func_001CEE38(0);
                if (level == 0) {
                    member->flags &= ~4;
                } else {
                    member->flags |= 4;
                }
            }
            break;
        }
        case 3:
            D_0023663C = 5;
            if (gFieldPad->pressed & 0xC0) {
                D_00236634 = ~D_00236634 & 1;
                func_001DBF20(D_00236634);
            }
            break;
        case 4:
            D_0023663C = 6;
            if (gFieldPad->pressed & 0xC0) {
                func_001F5AF0(~func_001F5B00() & 1);
            }
            break;
        case 5:
            D_0023663C = 7;
            if (gFieldPad->pressed & 0x40) {
                if (--D_00236640 < 0) {
                    D_00236640 = 0;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                if (++D_00236640 >= D_00239840.count) {
                    D_00236640 = D_00239840.count - 1;
                }
            }
            break;
        case 6:
            D_0023663C = 0x13;
            if (gFieldPad->pressed & 0x40) {
                D_00236644--;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236644++;
            }
            if (D_00236644 <= 0) {
                D_00236644 = 1;
            }
            if (D_00236644 >= 8) {
                D_00236644 = 7;
            }
            break;
        case 7:
            D_0023663C = 0x14;
            if (gFieldPad->pressed & 0xC0) {
                D_00236648 = D_00236648 == 0;
            }
            if (gFieldPad->pressed & 2) {
                if (D_00236648) {
                    func_0020CF50(D_00236644);
                    ScriptFlagSet((u16)(D_00236644 + 0x7FF), 1);
                } else {
                    func_0020D130(D_00236644);
                    ScriptFlagSet((u16)(D_00236644 + 0x7FF), 0);
                }
            }
            break;
        default:
            D_00236630 = 0;
            D_0023663C = 0;
            break;
        }
    }
    member = func_001CEE38(D_00236640);
    while (member == NULL) {
        member = func_001CEE38(--D_00236640);
    }
    DebugPrintf(0xA0002, STR_0023CC88);
    DebugPuts((D_0023663C + 5) | 0x10000, D_0023C168);
    DebugPrintf(0x20005, STR_0023CC90, gDebugOffOn[D_0023980C & 1]);
    DebugPrintf(0x20006, STR_0023CCA0, D_00239840.count);
    DebugPrintf(0x20007, STR_0023CCB0, names[D_00239804]);
    DebugPrintf(0x20008, STR_0023CCC0, member->model->x, member->model->y, member->model->z);
    DebugPrintf(0x20009, STR_0023CCE0, member->unk28);
    DebugPrintf(0x2000A, STR_0023CCF0, gDebugOffOn[D_00236634]);
    DebugPrintf(0x2000B, STR_0023CD08, gDebugOffOn[func_001F5B00()]);
    DebugPrintf(0x2000C, STR_0023CD18, D_00236640);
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
    DebugPrintf(0x20018, STR_0023CE00, D_00236644);
    DebugPrintf(0x20019, STR_0023CE10, sides[D_00236648]);
}
