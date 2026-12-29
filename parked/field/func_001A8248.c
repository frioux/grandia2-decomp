/* Not matching yet: score 1005. Differences left: not analysed beyond register
 * allocation and block layout; written for behaviour. */
#include "common.h"

typedef struct  {
    s32 handle;
    s8 state;
    s8 type;
    u8 attr;
    s8 sample;
    s16 voice;
    s16 bank;
    s16 volume;
    s16 unkE;
    s16 pan;
    s16 unk12;
    s16 left;
    s16 right;
    s32 base;
    s32 fadeIndex;
    s32 sound;
    s32 gain;
    s32 target;
    s32 duration;
    s32 position;
    s32 pitch;
    s32 doppler;
    u8 unk3C[0x24];
    s32 core;
    s32 userVolume;
} SdHandle;
typedef struct  {
    s8 type;
    u8 attr;
    s8 bank;
    u8 sample;
    union  {
        u32 key;
        struct  {
            u16 duration;
            s16 volume;
        } s;
    } u;
} SdSound;
typedef struct  {
    s8 state;
    s8 type;
    u8 unk2;
    u8 result;
    s32 unk4;
    s32 unk8;
    s32 position;
} SdStatus;
extern SdSound *sdSoundTable;
extern SdHandle *sdFindHandle(s32 handle);

typedef struct  {
    u16 id;
    u8 flags;
    u8 savedPortrait;
    u8 savedWait;
    u8 savedColor;
    u8 unk6;
    u8 forcedBox;
    u8 *script;
} MsgState;
typedef struct  {
    u8 state;
    u8 unk1;
    u16 flags;
    u16 x;
    u16 line;
    u8 rect[4];
    u8 prevX;
    u8 prevLine;
    u8 hasHighlight;
    u8 choice;
    u8 choiceCount;
    u8 pad11[3];
    f32 timer;
    u8 *text;
    u8 *scriptReturn[2];
    u8 *choiceText;
} MsgWindow;
typedef struct  {
    u8 kind;
    u8 flags;
    u8 unk2;
    u8 left;
    u8 top;
    u8 right;
    u8 bottom;
    u8 pad7;
    u16 width;
    u8 speed;
    u8 padB;
} MsgBox;
typedef struct  {
    u8 face;
    u8 state;
    u8 side;
    u8 unk3;
    u8 loaded;
    u8 named;
    u16 nameLength;
} MsgPortrait;
typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
} MsgChannel;
typedef struct  {
    s8 used;
    u8 flags;
    s16 sound;
    s8 unk4;
    s8 unk5;
    u16 unk6;
} SndSlot;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 count;
    SndSlot *slots;
    s32 unk10;
    struct  {
        s16 sound;
        s16 unk2;
    } voices[16];
} SndManager;
typedef struct  {
    u8 pad0[8];
    s32 held;
    s32 unkC;
    s32 pressed;
} FieldPad;
extern MsgState gMsgState;
extern MsgWindow gMsgWindow;
extern MsgChannel gMsgChannels[11];
extern MsgBox gMsgBoxes[2];
extern MsgPortrait gMsgPortraits[3];

s32 EvtScnrFlagGet(s32 flag);
SndManager *SndGetManager(void);
s32 SndAlloc(s32 sound);
s32 SndPlay(s32 handle, s32 sound);
s32 SndSetVolume(s32 handle, s32 volume, s32 time);
void SndFree(s32 handle);
typedef struct  {
    u8 pad0[0x4C];
    s8 count;
    s8 kind[6];
    s8 value[6];
    u8 pad59[0x13];
} Member;
typedef struct  {
    u8 pad0[0x44];
    u32 link;
    u8 pad48[8];
} Item;
typedef struct  {
    u8 pad0[0x1A];
    u8 set;
} Link;
typedef struct  {
    s8 entry;
    s8 rank;
    s8 limit;
    s8 unk3;
} Skill;
typedef struct  {
    Skill skill[6];
} Set;
extern s32 gMenuState[];
extern s32 gMenuMembers[];
extern s32 gMenuRedrawFlags;
extern s32 gMenuMemberCount;
extern u16 gMenuPage;
extern s32 gMenuHeadingTexList;
extern s32 gMenuNoHelpText;
extern FieldPad *gFieldPad;
extern Member *gMembers;
extern Item *gItemTable;
extern Set *gSetSkillBookTable;
extern s32 gOwnedSetSkillIds[];
extern u8 gMenuSetSkillMarks[][8][4];

void TextDrawSjisProportional(s32 file, void *slot, s32 offset, s32 size);
void MenuDrawItemName(s32 item, s32 row);
void MenuBuildOwnedSetSkills(void);
void MenuDrawSetSkillName(s32 id, s32 index);
void MenuDrawMemberSets(s32 member, s32 row, s32 count);
void MenuDrawSetSkillColumn(s32 id, s32 group, s32 first);
void MenuMovingWindowsClear(void);
void MenuWindowSlide(s32 a, s32 b, s32 c);
void MenuWindowPlaceOffside(s32 a, s32 b, s32 c);
Member *MemberRecalcStats(Member *member, s16 slot, s16 item, s16 column, s32 mode);
void MsgPlaySound(s32 sound);

void MenuSetSkillPageInput(void) {
    s32 who = gMenuState[0x78 / 4];
    s32 slot = gMenuState[0x7C / 4];
    s32 row = gMenuState[0x80 / 4];
    s32 *new_var;
    s32 column = gMenuState[0x84 / 4];
    s32 mode = gMenuState[0x88 / 4];
    s32 id = gMenuMembers[who];
    Member *member = gMembers;
    Item *items = gItemTable;
    Set *sets = gSetSkillBookTable;
    member += id;
    switch (gMenuPage) {
        new_var = (s32 *) 0x246A70;
        case 0x5000: {
            s32 pressed = gFieldPad->pressed;
            if (pressed & 4) {
                if (member->count == 0) {
                    MsgPlaySound(4);
                } else {
                    MsgPlaySound(2);
                    slot = 0;
                    gMenuPage += 0x100;
                    MenuWindowPlaceOffside(0, 3, 2);
                    MenuWindowSlide(1, 2, 1);
                    MenuWindowSlide(2, 3, 1);
                }
            } else
                if (pressed & 2) {
                MsgPlaySound(3);
                gMenuPage = 0xFFFF;
                MenuMovingWindowsClear();
            } else {
                if (pressed & 0x80) {
                    who++;
                }
                if (pressed & 0x40) {
                    who--;
                }
                if (who < 0) {
                    who = gMenuMemberCount - 1;
                }
                if (who >= gMenuMemberCount) {
                    who = 0;
                }
                if (pressed & 0xC0) {
                    if (gMenuMemberCount < 2) {
                        MsgPlaySound(4);
                    } else {
                        MsgPlaySound(1);
                        gMenuRedrawFlags |= 0x20;
                        MenuWindowPlaceOffside(0, 3, 2);
                        MenuWindowSlide(0, 2, 1);
                    }
                }
            }
            break;
        }
        case 0x5100: {
            s32 pressed = gFieldPad->pressed;
            if (pressed & 4) {
                if (mode == 0) {
                    if ((*((s32 *) 0x246A70)) == 0) {
                        MsgPlaySound(4);
                    } else {
                        MsgPlaySound(2);
                        gMenuPage += 0x100;
                        MenuWindowPlaceOffside(1, 4, 2);
                        MenuWindowPlaceOffside(2, 2, 2);
                        MenuWindowSlide(2, 3, 1);
                    }
                } else
                    if (member->kind[slot] == 0) {
                    MsgPlaySound(4);
                } else {
                    Member *result;
                    MsgPlaySound(3);
                    result = MemberRecalcStats(member, slot, 0, 0, 1);
                    MenuBuildOwnedSetSkills();
                    MenuDrawMemberSets(id, 4, result->count);
                    TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
                }
            } else
                if (pressed & 2) {
                MsgPlaySound(3);
                gMenuPage -= 0x100;
                MenuWindowPlaceOffside(1, 3, 2);
                MenuWindowPlaceOffside(2, 2, 2);
                MenuWindowSlide(0, 2, 1);
            } else
                if (pressed & 0xC0) {
                MsgPlaySound(1);
                if (gFieldPad->pressed & 0x40) {
                    mode = 0;
                }
                if (gFieldPad->pressed & 0x80) {
                    mode = 1;
                }
            } else
                if (pressed & 0x30) {
                if (pressed & 0x10) {
                    slot--;
                }
                if (pressed & 0x20) {
                    slot++;
                }
                if (slot < 0) {
                    slot = member->count - 1;
                }
                if (slot >= member->count) {
                    slot = 0;
                }
                MsgPlaySound(1);
                gMenuRedrawFlags |= 0x80;
            } else {
                if (pressed & 0x10000) {
                    who++;
                }
                if (pressed & 0x20000) {
                    who--;
                }
                if (who < 0) {
                    who = gMenuMemberCount - 1;
                }
                if (who >= gMenuMemberCount) {
                    who = 0;
                }
                if (pressed & 0x30000) {
                    if (gMenuMemberCount < 2) {
                        MsgPlaySound(4);
                    } else {
                        MsgPlaySound(1);
                        MenuWindowPlaceOffside(1, 3, 2);
                        MenuWindowPlaceOffside(2, 2, 2);
                        MenuWindowSlide(1, 2, 1);
                        MenuWindowSlide(2, 3, 1);
                        member = gMembers;
                        id = gMenuMembers[who];
                        do {
                        }
                        while (0);
                        member += id;
                        if (slot < 0) {
                            slot = member->count - 1;
                        }
                        if (slot >= member->count) {
                            slot = 0;
                        }
                        gMenuRedrawFlags |= 0x20;
                        if (member->kind[slot] != 0) {
                            MenuDrawSetSkillName(member->kind[slot], member->value[slot]);
                        } else {
                            TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
                        }
                    }
                }
            }
            break;
        }
        case 0x5200: {
            s32 pressed = gFieldPad->pressed;
            if (pressed & 4) {
                if (!(gMenuSetSkillMarks[row][column][0] != 0xFF)) {
                    s32 item = gOwnedSetSkillIds[row];
                    Set *set = sets + ((Link *) (((u8 *) items) + items[item].link))->set;
                    if (set->skill[column].rank == 0) {
                        MsgPlaySound(4);
                    } else {
                        MemberRecalcStats(member, slot, gOwnedSetSkillIds[row], column, 1);
                        MenuBuildOwnedSetSkills();
                        gMenuPage = 0x5100;
                        MsgPlaySound(2);
                        MenuWindowPlaceOffside(1, 4, 1);
                    }
                } else {
                    MsgPlaySound(4);
                }
            } else
                if (pressed & 2) {
                MsgPlaySound(3);
                gMenuPage -= 0x100;
                MenuWindowPlaceOffside(1, 4, 1);
            } else {
                s32 old;
                if (pressed & 0x20) {
                    column++;
                }
                if (pressed & 0x10) {
                    column--;
                }
                if (column >= 6) {
                    column = 0;
                }
                if (column < 0) {
                    column = 5;
                }
                if (pressed & 0x30) {
                    MsgPlaySound(1);
                    gMenuRedrawFlags |= 0x80;
                }
                pressed = gFieldPad->pressed;
                old = row;
                if (pressed & 0x80) {
                    row++;
                }
                if (pressed & 0x40) {
                    row--;
                }
                if (row < 0) {
                    row = (*((s32 *) 0x246A70)) - 1;
                }
                if (row >= (*new_var)) {
                    row = 0;
                }
                if (pressed & 0xC0) {
                    if (old != row) {
                        MsgPlaySound(1);
                        MenuDrawItemName(gOwnedSetSkillIds[row], 3);
                        MenuDrawSetSkillColumn(gOwnedSetSkillIds[row], 0, 4);
                        MenuDrawSetSkillName(gOwnedSetSkillIds[row], column);
                        MenuWindowPlaceOffside(2, 2, 2);
                        MenuWindowSlide(2, 3, 1);
                    } else {
                        MsgPlaySound(4);
                    }
                }
            }
            break;
        }
    }
    gMenuState[0x88 / 4] = mode;
    gMenuState[0x78 / 4] = who;
    gMenuState[0x7C / 4] = slot;
    gMenuState[0x80 / 4] = row;
    gMenuState[0x84 / 4] = column;
}
