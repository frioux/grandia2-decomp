#include "common.h"
#include "field_debug.h"
#include "slots.h"

typedef struct {
    u8 pad0[0xC0];
    s32 row;
    s32 answer;
    s32 page;
} PageData;
typedef struct {
    u32 state;
    u8 pad4[0x38];
} CardEntry;
typedef struct {
    u8 pad0[0x4C];
    s32 unk4C;
} CardInfo;
extern s32 D_00237298;
extern PageData gMenuState;
extern void *gMenuEntryLists;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern u16 gMenuPage;
extern s8 gDebugEnabled;
extern s32 D_0023A38C;
extern CardEntry *D_0023A390;
extern s8 gFieldMenuOpen;
extern s32 D_0024683C;

void FieldHeapFree(void *p);
void MsgPlaySound(s32 sound);
void func_00188CE8(void);
void MenuFreeTextures(s32 value);
void func_001A3E50(s32 value);
void MenuDrawEntryName(u8 *entry);
void MenuBuildPartyOrder(void);
void MenuCardRowsDraw(void);
CardInfo *McGetWork(s32 page);
void func_00204AE0(s32 page);
void func_00204B48(s32 page);
void func_00204C08(s32 page);
void McUpdate(s32 page, s32 row);
void func_00205468(s32 value);
void SaveSlotRead(s32 page, s32 row);
void SaveFileRead(s32 page, s32 row);
void SaveFileAnalyze(void);
s32 PartyAddMember(s32 id);
s32 FieldPartyRemove(s32 id);

void MenuCardListInput(void) {
    s32 unused[4];
    s32 page = gMenuState.page;
    s32 count = gDebugEnabled ? 0x17 : 0xA;
    CardEntry *entry = D_0023A390;
    s32 answer = gMenuState.answer;
    s32 row = gMenuState.row;
    s32 oldPage = page;
    CardInfo *info = McGetWork(page);
    s32 i;
    void *heap;

    switch (D_00237298) {
        case 1:
            break;
        case 2:
            (*(void (**)(void *, s32, s32))memsetSlot)(D_0023A390, 0, count * sizeof(CardEntry));
            for (i = 0; i < count; i++) {
                SaveSlotRead(page, i);
                if ((entry->state == 0xFFFFFF01) || (entry->state == 0xFFFFFF03)) {
                    D_00237298 = 0;
                    MenuDrawEntryName((u8 *)&D_0023A390[row]);
                    return;
                }
                entry++;
            }
            MenuCardRowsDraw();
            MenuDrawEntryName((u8 *)&D_0023A390[row]);
            D_00237298 = 0;
            break;
        default:
            if ((entry->state != 0xFFFFFF01) && (info->unk4C != 1)) {
                D_00237298 = 1;
            }
            if (gMenuPage == 0xE800) {
                if (gFieldPad->pressed & 0x20) {
                    row++;
                }
                if (gFieldPad->pressed & 0x10000) {
                    page++;
                }
                if (gFieldPad->pressed & 0x10) {
                    row--;
                }
                if (gFieldPad->pressed & 0x20000) {
                    page--;
                }
                if (row < 0) {
                    D_0024683C = count - 6;
                    row = count - 1;
                    MenuCardRowsDraw();
                }
                if (row >= count) {
                    row = 0;
                    D_0024683C = 0;
                    MenuCardRowsDraw();
                }
                if (page < 0) {
                    page = 1;
                }
                if (page >= 2) {
                    page = 0;
                }
                if (row >= (D_0024683C + 6)) {
                    D_0024683C++;
                    MenuCardRowsDraw();
                }
                if (row < D_0024683C) {
                    D_0024683C--;
                    MenuCardRowsDraw();
                }
                if (gFieldPad->pressed & 0x30) {
                    MsgPlaySound(1);
                    MenuDrawEntryName((u8 *)&D_0023A390[row]);
                }
                if (gFieldPad->pressed & 0x30000) {
                    MsgPlaySound(1);
                    func_00204B48(oldPage);
                    func_00204AE0(page);
                    D_00237298 = 1;
                }
                if (gFieldPad->pressed & 4) {
                    if (D_0023A390[row].state == 0) {
                        MsgPlaySound(2);
                        gMenuPage = 0xE810;
                    } else {
                        MsgPlaySound(4);
                    }
                }
                if (gFieldPad->pressed & 2) {
                    MsgPlaySound(3);
                    func_00204C08(oldPage);
                    func_00188CE8();
                    func_001A3E50(1);
                    gFieldMenuOpen = 3;
                    gFieldPad->held = 0;
                    gFieldPad->pressed = 0;
                }
            } else {
                if (gFieldPad->pressed & 0x40) {
                    MsgPlaySound(1);
                    answer = 0;
                }
                if (gFieldPad->pressed & 0x80) {
                    MsgPlaySound(1);
                    answer = 1;
                }
                if (gFieldPad->pressed & 4) {
                    MsgPlaySound(2);
                    if (answer == 0) {
                        MenuBuildPartyOrder();
                        for (i = 0; i < gMenuMemberCount; i++) {
                            FieldPartyRemove(gMenuMembers[i]);
                        }
                        SaveFileRead(page, row);
                        while (mcStat(page) != 0) {
                        }
                        SaveFileAnalyze();
                        func_00205468(D_0023A38C);
                        D_00237298 = 1;
                        func_00204C08(page);
                        func_00188CE8();
                        MenuFreeTextures(1);
                        heap = gMenuEntryLists;
                        gFieldMenuOpen = 0;
                        FieldHeapFree(heap);
                        MenuBuildPartyOrder();
                        for (i = 0; i < gMenuMemberCount; i++) {
                            PartyAddMember(gMenuMembers[i]);
                        }
                    }
                    gMenuPage = 0xE800;
                }
                if (gFieldPad->pressed & 2) {
                    MsgPlaySound(3);
                    gMenuPage = 0xE800;
                }
            }
            break;
    }
    gMenuState.answer = answer;
    gMenuState.row = row;
    gMenuState.page = page;
    McUpdate(page, row);
}
