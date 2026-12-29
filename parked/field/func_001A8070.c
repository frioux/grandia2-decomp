/* PARKED at score 110: the disc keeps the value of word 0x68 in a saved
 * register, as if it were read once and used across calls. */
#include "common.h"

typedef struct {
    s8 unk0;
    u8 pad1;
    u16 unk2;
} Slot;

typedef struct {
    Slot slots[6];
} Row;

extern s32 gMenuState[];
extern s32 gMenuMembers[];
extern u16 gMenuPage;
extern Row *D_0023A380;
extern s32 D_002468C0[];
extern s32 gOwnedSetSkillIds[];

void MenuDrawItemName(s32 member, s32 arg);
void MenuDrawItemHelp();
void MenuDrawSlotSkillHelp(s32 member, s32 index);
void MenuDrawSlotColumn(s32 member, s32 page, s32 count, s32 arg);
void MenuDrawSkillName(s8 arg0, u16 arg1);
void MenuDrawSkills(s32 member, s32 row);
void MenuDrawSetSkillName(s32 member, s32 index);
void MenuDrawSetSkillColumn(s32 member, s32 arg1, s32 arg2);

void MenuSetSkillSetupHelp(void) {
    s32 offset = gMenuState[0x74 / 4];
    s32 row2 = gMenuState[0x68 / 4];
    s32 index = gMenuState[0x6C / 4];
    s32 member = gMenuMembers[gMenuState[0x60 / 4]];
    s32 row3 = gMenuState[0x70 / 4];
    Row *row = D_0023A380;
    s32 slot = gMenuState[0x64 / 4];
    row += member + 1;
    switch (gMenuPage) {
        case 0x4010:
            MenuDrawSkills(member, 4);
            MenuDrawSkillName(row->slots[slot].unk0, row->slots[slot].unk2);
            break;
        case 0x4110:
            MenuDrawItemName(gOwnedSetSkillIds[row2], 2);
            MenuDrawSetSkillColumn(gOwnedSetSkillIds[row2], 0, 4);
            MenuDrawItemHelp(gOwnedSetSkillIds[row2], 0xE);
            MenuDrawSetSkillName(gOwnedSetSkillIds[row2], index);
            break;
        case 0x4210:
            MenuDrawItemName(D_002468C0[row3], 2);
            MenuDrawSlotColumn(D_002468C0[row3], offset / 6, 4, -1);
            MenuDrawItemHelp(D_002468C0[row3], 0xE, row2);
            MenuDrawSlotSkillHelp(D_002468C0[row3], offset);
            break;
    }
}
