#include "common.h"
#include "field_debug.h"
#include "slots.h"
#include "field_menu_state.h"

typedef struct {
    u32 state;
    u8 pad4[0x38];
} CardEntry;
typedef struct {
    u8 pad0[0x4C];
    s32 unk4C;
} CardInfo;
extern s32 gMenuCardStep;
extern void *gMenuEntryLists;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern u16 gMenuPage;
extern s8 gDebugEnabled;
extern s32 gSaveImageData;
extern CardEntry *gMenuSaveList;
extern s8 gFieldMenuOpen;
extern s32 gMenuCardTopRow;

void FieldHeapFree(void *p);
void MsgPlaySound(s32 sound);
void MenuOpenFlagsClear(void);
void MenuFreeTextures(s32 value);
void func_001A3E50(s32 value);
void MenuDrawEntryName(u8 *entry);
void MenuBuildPartyOrder(void);
void MenuCardRowsDraw(void);
CardInfo *McGetWork(s32 page);
void SaveCardOpen(s32 page);
void SaveCardSwitchOut(s32 page);
void SaveCardClose(s32 page);
void McUpdate(s32 page, s32 row);
void SaveGameApply(s32 value);
void SaveSlotRead(s32 page, s32 row);
void SaveFileRead(s32 page, s32 row);
void SaveFileAnalyze(void);
s32 PartyAddMember(s32 id);
s32 FieldPartyRemove(s32 id);

/* cursor handling of the load screen: the save list, then the confirmation */
void MenuCardListInput(void) {
    s32 unused[4];
    s32 page = gMenuState.card.port;
    s32 count = gDebugEnabled ? 0x17 : 0xA;
    CardEntry *entry = gMenuSaveList;
    s32 answer = gMenuState.card.answer;
    s32 row = gMenuState.card.row;
    s32 oldPage = page;
    CardInfo *info = McGetWork(page);
    s32 i;
    void *heap;

    switch (gMenuCardStep) {
        case 1:
            break;
        case 2:
            (*(void (**)(void *, s32, s32))memsetSlot)(gMenuSaveList, 0, count * sizeof(CardEntry));
            for (i = 0; i < count; i++) {
                SaveSlotRead(page, i);
                if ((entry->state == 0xFFFFFF01) || (entry->state == 0xFFFFFF03)) {
                    gMenuCardStep = 0;
                    MenuDrawEntryName((u8 *)&gMenuSaveList[row]);
                    return;
                }
                entry++;
            }
            MenuCardRowsDraw();
            MenuDrawEntryName((u8 *)&gMenuSaveList[row]);
            gMenuCardStep = 0;
            break;
        default:
            if ((entry->state != 0xFFFFFF01) && (info->unk4C != 1)) {
                gMenuCardStep = 1;
            }
            if (gMenuPage == 0xE800) {
                if (gFieldPad->pressed & PAD_DOWN) {
                    row++;
                }
                if (gFieldPad->pressed & PAD_TRIGGER_R) {
                    page++;
                }
                if (gFieldPad->pressed & PAD_UP) {
                    row--;
                }
                if (gFieldPad->pressed & PAD_TRIGGER_L) {
                    page--;
                }
                if (row < 0) {
                    gMenuCardTopRow = count - 6;
                    row = count - 1;
                    MenuCardRowsDraw();
                }
                if (row >= count) {
                    row = 0;
                    gMenuCardTopRow = 0;
                    MenuCardRowsDraw();
                }
                if (page < 0) {
                    page = 1;
                }
                if (page >= 2) {
                    page = 0;
                }
                if (row >= (gMenuCardTopRow + 6)) {
                    gMenuCardTopRow++;
                    MenuCardRowsDraw();
                }
                if (row < gMenuCardTopRow) {
                    gMenuCardTopRow--;
                    MenuCardRowsDraw();
                }
                if (gFieldPad->pressed & (PAD_UP | PAD_DOWN)) {
                    MsgPlaySound(1);
                    MenuDrawEntryName((u8 *)&gMenuSaveList[row]);
                }
                if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                    MsgPlaySound(1);
                    SaveCardSwitchOut(oldPage);
                    SaveCardOpen(page);
                    gMenuCardStep = 1;
                }
                if (gFieldPad->pressed & PAD_A) {
                    if (gMenuSaveList[row].state == 0) {
                        MsgPlaySound(2);
                        gMenuPage = 0xE810;
                    } else {
                        MsgPlaySound(4);
                    }
                }
                if (gFieldPad->pressed & PAD_B) {
                    MsgPlaySound(3);
                    SaveCardClose(oldPage);
                    MenuOpenFlagsClear();
                    func_001A3E50(1);
                    gFieldMenuOpen = 3;
                    gFieldPad->held = 0;
                    gFieldPad->pressed = 0;
                }
            } else {
                if (gFieldPad->pressed & PAD_LEFT) {
                    MsgPlaySound(1);
                    answer = 0;
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    MsgPlaySound(1);
                    answer = 1;
                }
                if (gFieldPad->pressed & PAD_A) {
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
                        SaveGameApply(gSaveImageData);
                        gMenuCardStep = 1;
                        SaveCardClose(page);
                        MenuOpenFlagsClear();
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
                if (gFieldPad->pressed & PAD_B) {
                    MsgPlaySound(3);
                    gMenuPage = 0xE800;
                }
            }
            break;
    }
    gMenuState.card.answer = answer;
    gMenuState.card.row = row;
    gMenuState.card.port = page;
    McUpdate(page, row);
}
