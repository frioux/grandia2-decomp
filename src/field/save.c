/*
 * Saving and loading: the memory card's state machine, building the save data
 * from the game's state and putting it back, and the save screen's rows.
 */

#include "common.h"
#include "slots.h"
#include "field_camera.h"
#include "save_file.h"
#include "sys_vars.h"

#define copy(to, from, size) ((s32 (*)(void *, void *, s32)) * (s32 *) memcpySlot)(to, from, size)
#define copy(to, from, size) (*(s32(**)(void *, void *, s32)) memcpySlot)(to, from, size)
#define SAVE_SIZE 0xE84
#define BackupFileSize ((s32 (*)(s32, s32, s32)) * (s32 *) buCalcBackupFileSizeSlot)
#define BackupFileMake (*(s32(**)(s32, BackupHeader *)) buMakeBackupFileImageSlot)

typedef struct {
    u8 pad0[0x4C];
    s32 unk4C;
    u8 pad50[0x4];
    u32 unk54;
    s32 unk58;
} S204AE0_temp_v0;

typedef struct  {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x44];
    s32 unk4C;
} S204C30Info;

typedef struct  {
    u8 pad0[2];
    u16 unk2;
    u8 pad4[0x48];
    s32 unk4C;
    u8 pad50[0xC];
} S204C30Slot;

typedef struct {
    s32 handle;
    s32 sound;
    s32 unk8;
} MsgChannel;

typedef struct  {
    void *pos;
    s32 unk4;
    s32 width;
    s32 height;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    void *unk1C;
} S205BD0;

typedef struct  {
    u8 *data;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} S205E10Window;

typedef struct  {
    s32 state;
    s32 unk4;
    s32 unk8;
    u8 name[0x20];
    u8 unk2C;
    u8 ids[8];
    u8 unk35;
    u8 pad36[6];
} S23A390;

typedef struct {
    u8 id;
    u8 pad1[0x6B];
} S205FC0Member;

typedef struct {
    u8 pad0[0x9A];
    S205FC0Member members[8];
} S205FC0Save;

/* what a memory card file is made from: the Dreamcast library's file header */
typedef struct {
    char vmsComment[0x12];
    char bootComment[0x22];
    char gameId[0x10];
    u8 *iconPalette;
    u8 *iconData;
    s16 iconCount;
    s16 iconSpeed;
    u8 *visual;
    s16 visualType;
    u8 *save;
    s32 saveSize;
} BackupHeader;

typedef struct {
    u8 pad0[0x58];
    s32 size;
} Info;

typedef struct {
    u16 w;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
} Color;

extern s32 McGetWork();
extern void McMount(s32);
extern s32 gMcOperation;
extern void McUnmount(s32 slot);
extern void MenuScreenFade(s32);
extern s32 gMenuCardStep;
extern u8 gFieldMenuOpen;
extern u16 gMenuPage;
extern S204C30Slot *gMcWork;
extern s32 gMcUpdateFrames;
extern void EvtScnrFlagSet(s32, s32);
extern char gSaveFileNamePrefix[];
extern char gSaveGameName[];
extern MsgChannel gMsgChannels[11];
extern u16 gFieldMap;
extern s32 PlayTimeSessionSeconds(void);
extern s32 MsgTextCopy(s32, u8 *, s32);
extern f32 *PartyLeaderGetPosition(void);
extern s16 gMsgBuiltinPending;
extern s32 gFieldProgramArg;
extern void FieldMapRequest(s32, s32);
extern s32 EvtScnrFlagGet(s32);
extern S23A390 *gMenuSaveList;
extern u8 gMenuTextTexList[];
extern s32 gMenuCardText[];
extern s32 gMenuCardFooterText;
extern s32 gMenuCardRowText;
extern s32 gMenuCardRowText2000;
extern s32 gMenuCardRowText3000;
extern s32 gMenuCardRowText4000;
extern s32 gMenuCardRowText5000;
extern s32 gMenuCardRowText6000;
extern s32 gMenuCardRowText7000;
extern s32 gMenuCardRowText8000;
extern s32 gMenuCardRowText9000;
extern s32 gMenuCardRowTextA000;
extern s32 SaveTextLinesDraw(s32);
extern void TextDrawSjisProportional(s32, void *, s32, s32);
extern void TextRenderSjisString(S205BD0 *, s32);
extern s32 gMenuCardMessage0Text;
extern s32 gMenuCardSaveEmpty;
extern s32 gMenuCardMessage1EmptyText;
extern s32 gMenuCardMessage1Text;
extern s32 gMenuCardMessage2Text;
extern s32 gMenuCardMessage3Text;
extern u8 *gSaveImageData;
extern s32 gSaveFileBuffer;
extern void McFormat(s32);
extern u8 *gMenuCardIcons;
extern u8 *gSaveNewImage;
extern u8 *gSaveVisual;
extern char gSaveBootCommentText[];
extern char gSaveVmsCommentText[];
extern s32 MenuPickRandomMember(void);
extern void FontCodeFromChar(u16 *, u16 *);
extern s32 McSaveStartDated(s32, char *, s32, s32);
extern void McDelete(s32, char *);
extern s32 McRead(s32, char *, s32);
extern char gSaveFileName[]; /* a string not in this file's .rodata run */

void SaveFileName(u8 value, char *out);
void SaveSlotsClear(void);

void SaveCardOpen(s32 arg0) {
    S204AE0_temp_v0 *temp_v0;
    temp_v0 = McGetWork();
    if (((u32) (temp_v0->unk54)) > 0xDFFFU) {
        temp_v0->unk4C = 0;
        temp_v0->unk54 = 0U;
        temp_v0->unk58 = 0;
        return;
    }
    McMount(arg0);
    SaveSlotsClear();
    gMcOperation = 5;
}

void SaveCardSwitchOut(s32 slot) {
    McUnmount(slot);
}

void SaveCardOpenStub(void) {
}

void SaveCardCloseStub(void) {
}

void SaveScreenOpen(void) {
    gFieldMenuOpen = 1;
    gMenuCardStep = 1;
    gMenuPage = 0xE000;
    mcInit(0, 0, 0, 0);
    MenuScreenFade(1);
}

void SaveScreenOpenWithCard(s32 arg0) {
    gFieldMenuOpen = 1;
    gMenuCardStep = 1;
    gMenuPage = 0xE800;
    SaveCardOpenStub();
    SaveCardOpen(arg0);
}

void SaveCardClose(s32 arg0) {
    SaveCardCloseStub();
    McUnmount(arg0);
}

void McUpdate(s32 slot, s32 file) {
    char name[0x20];
    S204C30Info *info;
    gMcUpdateFrames++;
    info = McGetWork(slot);
    EvtScnrFlagSet(0x8D0, 0);
    switch (gMcOperation) {
        case 2:
            EvtScnrFlagSet(0x8D0, 1);
            break;
        case 3:
            EvtScnrFlagSet(0x8D0, 1);
            break;
        case 4:
            EvtScnrFlagSet(0x8D0, 1);
            break;
        case 5:
            EvtScnrFlagSet(0x8D0, 1);
            break;
        case 6:
            break;
        case 7:
            EvtScnrFlagSet(0x8D0, 1);
            break;
    }
    switch (gMcOperation) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            *(*((volatile s32 **) 0x104010)) = 3;
            do {
            if (mcStat(slot) == 0) {
                if (info->unk4 == 0) {
                    *(*((s32 **) 0x104010)) = 2;
                } else {
                    *(*((s32 **) 0x104010)) = 1;
                }
                gMcUpdateFrames = 0;
            }
        }
        while (0); /* matching quirk */
            break;
        case 1:
        case 6:
            if ((*(*((s32 **) 0x104010))) != 0) {
            if ((gMcWork[slot].unk4C != 1) || (gMcWork[slot].unk2 != 1)) {
                *(*((s32 **) 0x104010)) = 0;
            }
        }
            break;
    }
    if (((*(*((s32 **) 0x104010))) == 1) || ((*(*((s32 **) 0x104010))) == 2)) {
        if (gMcUpdateFrames >= 15) {
            if (slot) {
                *(*((s32 **) 0x104010)) = 0;
            } else {
                *(*((s32 **) 0x104010)) = 0;
            }
        }
    }
    switch (gMcOperation) {
        case 0:
            do {
            if (info->unk4C != 0) {
                gMcOperation = 1;
            }
        }
        while (0); /* matching quirk */
            break;
        case 1:
            SaveFileName(file, name);
            if (info->unk4C == 0) {
            gMcOperation = 0;
        }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            if (mcStat(slot) == 0) {
            gMcOperation = 6;
        }
            break;
        case 6:
            if (gMenuCardStep == 1) {
            gMenuCardStep = 2;
        }
            break;
    }
}

void SaveFileName(u8 value, char *out) {
    (*(void (**)(char *, char *, char *, s32))sprintfSlot)(out, STR_00244A90, gSaveFileNamePrefix, value);
}

/* fills in a save file from the state of the game */
void SaveGameBuild(SaveFile *file) {
    SaveStatus *data = gSaveData;
    f32 *pos;
    u32 i;
    s32 unused[16];
    u8 c;

    for (i = 0; i < sizeof(SaveFile); i++) {
        ((u8 *) file)[i] = 0;
    }
    for (i = 0; i < 14; i++) {
        c = gSaveGameName[i];
        file->name[i] = c;
        file->nameCopy[i] = c;
    }
    file->checkCopy = file->check = 0;
    *gSaveMapNumber = gFieldMap;
    file->playFrames = data->playFrames + PlayTimeSessionSeconds() * 30;
    if (file->playFrames > SAVE_FRAMES_MAX) {
        file->playFrames = SAVE_FRAMES_MAX;
    }
    MsgTextCopy(0xE000, file->place, 0);
    file->chapter = gMsgChannels[0].sound;
    file->options = data->options;
    file->gold = data->gold;
    file->skillPoints = data->skillPoints;
    file->magicPoints = data->magicPoints;
    file->encounters = data->encounters;
    file->escapes = data->escapes;
    file->defeats = data->defeats;
    file->continues = data->continues;
    pos = PartyLeaderGetPosition();
    file->pos[0] = pos[0];
    file->pos[1] = pos[1];
    file->pos[2] = pos[2];
    file->pitch = camField.pitch;
    file->yaw = camField.yaw;
    file->roll = camField.roll;
    file->screenX = data->screenX;
    file->screenY = data->screenY;
    file->ai = data->ai;
    for (i = 0; i < 7; i++) {
        file->members[i] = gMembers[i];
        file->skills[i] = gMemberSkillTable[i + 1];
    }
    for (i = 0; i < 11; i++) {
        file->books[i] = gSkillBookTable[i];
    }
    for (i = 0; i < 10; i++) {
        file->setBooks[i] = gSetSkillBookTable[i];
    }
    file->unk65C = data->rage;
    file->unk668 = data->unk668;
    EvtScnrFlagSet(0x8C8, gDebugEnabled);
    copy(file->itemCount, data->itemCount, 0x400);
    copy(file->vars, data->vars, 0x100);
    copy(file->flagsD34, data->flags524, 0x20);
    copy(file->flagsD54, data->flags544, 0x20);
    copy(file->flagsD74, data->flags564, 0x10);
    copy(file->flagsD84, data->flags574, 0xA0);
    copy(file->flagsE24, data->flags614, 0x20);
    copy(file->flagsE44, data->flags634, 8);
    copy(file->flagsE4C, data->flags63C, 0x10);
    copy(file->flagsE5C, data->flags64C, 0x10);
    NO_TAIL_CALL();
}

/* puts back the state of the game from a save file */
void SaveGameApply(SaveFile *file) {
    SaveStatus *data = gSaveData;
    struct {
        f32 x, y, z;
    } pos;
    s32 on;
    s32 *flags;
    s32 i;

    data->playFrames = file->playFrames;
    if (data->playFrames > SAVE_FRAMES_MAX) {
        data->playFrames = SAVE_FRAMES_MAX;
    }
    gMsgBuiltinPending = file->chapter;
    pos.x = file->pos[0];
    pos.y = file->pos[1];
    pos.z = file->pos[2];
    data->options = file->options;
    data->gold = file->gold;
    data->skillPoints = file->skillPoints;
    data->magicPoints = file->magicPoints;
    data->encounters = file->encounters;
    data->escapes = file->escapes;
    data->defeats = file->defeats;
    data->continues = file->continues;
    flags = &sysOptionFlags;
    on = data->options & 2;
    *flags = (*flags & ~1) | (on != 0);
    camField.pitch = file->pitch;
    camField.yaw = file->yaw;
    camField.roll = file->roll;
    data->screenX = file->screenX;
    data->screenY = file->screenY;
    data->ai = file->ai;
    if (*(s8 *) &file->skills[0] == 0) {
        for (i = 0; i < 7; i++) {
            gMembers[i] = file->members[i];
            gMemberSkillTable[i] = file->skills[i];
        }
    } else {
        for (i = 0; i < 7; i++) {
            gMembers[i] = file->members[i];
            gMemberSkillTable[i + 1] = file->skills[i];
        }
    }
    for (i = 0; i < 11; i++) {
        gSkillBookTable[i] = file->books[i];
    }
    for (i = 0; i < 10; i++) {
        gSetSkillBookTable[i] = file->setBooks[i];
    }
    data->unk668 = file->unk668;
    data->rage = file->unk65C;
    copy(data->itemCount, file->itemCount, 0x400);
    copy(data->vars, file->vars, 0x100);
    copy(data->flags524, file->flagsD34, 0x20);
    copy(data->flags544, file->flagsD54, 0x20);
    copy(data->flags564, file->flagsD74, 0x10);
    copy(data->flags574, file->flagsD84, 0xA0);
    copy(data->flags614, file->flagsE24, 0x20);
    copy(data->flags634, file->flagsE44, 8);
    copy(data->flags63C, file->flagsE4C, 0x10);
    copy(data->flags64C, file->flagsE5C, 0x10);
    if (!(gFieldProgramArg & 1)) {
        FieldMapRequest(*gSaveMapNumber, -1);
    }
    gDebugEnabled = EvtScnrFlagGet(0x8C8);
}

/* whether either of the two names differs from the game's */
s32 SaveNameDiffers(u8 *data) {
    u8 *second = data + 0xE74;
    char *name = gSaveGameName;
    s32 differs = 0;
    u32 i;

    for (i = 0; i < 0xE; i++) {
        if (data[i] ^ *name) {
            differs = 1;
        }
        if (second[i] ^ *name) {
            differs = 1;
        }
        name++;
    }
    return differs;
}

void SaveRowTextDraw(s32 id, s32 slot) {
    S205BD0 r;
    s32 page = slot & 0xF;
    u8 *name = gMenuSaveList;
    name += id * 60;
    r.pos = gMenuTextTexList;
    r.unk4 = page;
    r.width = 0x200;
    r.height = 0x18;
    r.unk10 = 0;
    r.unk14 = 0;
    r.unk18 = 0x200;
    switch (id & 0xF000) {
        case 0x1000:
            SaveTextLinesDraw(gMenuCardRowText);
            break;
        case 0x2000:
            SaveTextLinesDraw(gMenuCardRowText2000);
            break;
        case 0x3000:
            TextDrawSjisProportional(gMenuCardRowText3000, gMenuTextTexList, page, 0x200);
            break;
        case 0x4000:
            TextDrawSjisProportional(gMenuCardRowText4000, gMenuTextTexList, page, 0x200);
            break;
        case 0x5000:
            TextDrawSjisProportional(gMenuCardRowText5000, gMenuTextTexList, page, 0x200);
            break;
        case 0x6000:
            SaveTextLinesDraw(gMenuCardRowText6000);
            TextDrawSjisProportional(gMenuCardFooterText, gMenuTextTexList, 0xB, 0x80);
            break;
        case 0x7000:
            SaveTextLinesDraw(gMenuCardRowText7000);
            TextDrawSjisProportional(gMenuCardFooterText, gMenuTextTexList, 0xB, 0x80);
            break;
        case 0x8000:
            SaveTextLinesDraw(gMenuCardRowText8000);
            break;
        case 0x9000:
            TextDrawSjisProportional(gMenuCardRowText9000, gMenuTextTexList, page, 0x200);
            TextDrawSjisProportional(gMenuCardFooterText, gMenuTextTexList, 0xB, 0x80);
            break;
        case 0xA000:
            SaveTextLinesDraw(gMenuCardRowTextA000);
            TextDrawSjisProportional(gMenuCardFooterText, gMenuTextTexList, 0xB, 0x80);
            break;
        case 0xB000:
            SaveTextLinesDraw(gMenuCardText[14]);
            TextDrawSjisProportional(gMenuCardText[18], gMenuTextTexList, 0xB, 0x80);
            break;
        default:
            r.width = 0x1B0;
            r.unk1C = name + 0xC;
            TextRenderSjisString(&r, 0x20);
            break;
    }
}

void SaveMessageDraw(s32 kind) {
    S205E10Window window;
    window.data = gMenuTextTexList;
    window.unkC = 0x18;
    window.unk4 = 0;
    window.unk8 = 0x200;
    window.unk10 = 0;
    window.unk18 = 0x200;
    window.unk14 = 0;
    switch (kind) {
        case 0:
            SaveTextLinesDraw(gMenuCardMessage0Text);
            break;
        case 1:
            if (gMenuCardSaveEmpty != 0) {
            SaveTextLinesDraw(gMenuCardMessage1EmptyText);
        } else {
            SaveTextLinesDraw(gMenuCardMessage1Text);
        }
            break;
        case 2:
            SaveTextLinesDraw(gMenuCardMessage2Text);
            break;
        case 3:
            SaveTextLinesDraw(gMenuCardMessage3Text);
            break;
        case 4:
            SaveTextLinesDraw(gMenuCardText[27]);
            TextDrawSjisProportional(gMenuCardText[24], gMenuTextTexList, 0, 0x200);
            break;
        case 5:
            SaveTextLinesDraw(gMenuCardText[27]);
            TextDrawSjisProportional(gMenuCardText[25], gMenuTextTexList, 0, 0x200);
            break;
        case 6:
            SaveTextLinesDraw(gMenuCardText[27]);
            TextDrawSjisProportional(gMenuCardText[26], gMenuTextTexList, 0, 0x200);
            break;
    }
}

void SaveSlotsClear(void) {
    s32 (*new_var2)(); /* matching quirk */
    s32 (**new_var)(s32, s32, s32); /* matching quirk */
    s32 (*new_var3)(); /* matching quirk */
    s32 new_var4; /* matching quirk */
    new_var = &(*((s32 (**)(s32, s32, s32)) memsetSlot));
    new_var4 = (s32)gMenuSaveList;
    if (*(s8 *)&gDebugEnabled != 0) {
        (*new_var)(new_var4, 0, 0x564);
        return;
    }
    new_var3 = *((s32 (**)()) memsetSlot);
    (new_var2 = new_var3)(new_var4, 0, 0x258);
}

void SaveSlotRead(void *unused, s32 slot) {
    S23A390 *s = gMenuSaveList;
    s32 i;
    s += slot;
    switch (s->state) {
        case 0:
            if (SaveNameDiffers(gSaveImageData) == 0) {
            for (i = 0; i < 0x20; i++) {
                s->name[i] = 0;
            }
            (*((void (**)(u8 *, u8 *, s32)) memcpySlot))(s->name, gSaveImageData + 0x14, 0x20);
            s->unk8 = *((s32 *) (gSaveImageData + 0x10));
            s->unk2C = gSaveImageData[0xD34];
            s->unk35 = gSaveImageData[0xD3E];
            for (i = 0; i < 8; i++) {
                                s->ids[i] = ((S205FC0Save *) gSaveImageData)->members[i].id;
            }
        } else {
            s->state = -0xBF;
        }
            break;
        case -0xFF:
            SaveRowTextDraw(slot + 0x1000, 0);
            break;
        case -0xFD:
            SaveRowTextDraw(slot + 0x2000, 0);
            break;
    }
    (*((void (**)(s32, s32, s32)) memsetSlot))(gSaveFileBuffer, 0, 0x2400);
}

void SaveStatusDraw(s32 which) {
    switch (which) {
    case 1:
        SaveRowTextDraw(0x6000, 0);
        break;
    case 2:
        SaveRowTextDraw(0x7000, 0);
        break;
    case 3:
        SaveRowTextDraw(0x9000, 0);
        break;
    case 4:
        SaveRowTextDraw(0xA000, 0);
        break;
    case 5:
        SaveRowTextDraw(0xB000, 0);
        break;
    }
}

s32 SaveCardFormat(s32 port) {
    u8 info[0x40];

    gMcOperation = 7;
    if ((*(s32 (**)(s32, u8 *)) mcGetDiskInfoSlot)(port, info) != 0xFFFFFF03) {
        return 0;
    }
    McFormat(port);
    return 0;
}

/* starts writing a save file: its comment comes from the save's own title */
u32 SaveFileWriteStart(s32 port, s32 file) {
    BackupHeader header;
    char title[0x10];
    char path[0x20];
    char name[0x30];
    u16 wide;
    u16 code;
    u8 *palette;
    u8 *icon;
    u8 *visual;
    u8 *text;
    s32 length = 9;
    s32 member;
    s32 picked;
    s32 result;
    s32 status;

    (*(void (**)(void *, s32, s32)) memsetSlot)(title, 0, 0x10);
    (*(void (**)(void *, s32, s32)) memsetSlot)(&header, 0, 0x60);
    (*(void (**)(void *, s32, s32)) memsetSlot)(name, 0, 0x22);
    SaveFileName(file, path);
    picked = MenuPickRandomMember();
    if (picked >= 9) {
        picked = 0;
    }
    member = picked;
    palette = gMenuCardIcons + (member << 11);
    icon = palette + 0x20;
    visual = gSaveVisual;
    gSaveImageData = gSaveNewImage;
    SaveGameBuild(gSaveImageData);
    gSaveImageData[0xE71] = member;
    text = gSaveImageData + 0x14;
    (*(s32(**)(void *, char *)) strcpySlot)(name, gSaveBootCommentText);
    do {
        if (text[1] >= 0xF0) {
            code = text[1];
            code = text[0] + (code << 8);
            text += 2;
        } else {
            code = text[0];
            text++;
        }
        FontCodeFromChar(&wide, &code);
        if (wide != 0x8145) {
            if ((u32) (wide - 0x81) < 0x1F || (u32) (wide - 0xE0) < 0x1D) {
                name[length++] = wide >> 8;
                name[length++] = wide;
            } else {
                name[length++] = wide;
            }
        }
        if (length >= 0x20)
            break;
    } while (text[0] >= 0x20);
    (*(void (**)(void *, char *)) strcpySlot)(header.vmsComment, gSaveVmsCommentText);
    (*(s32(**)(void *, char *)) strcpySlot)(header.bootComment, name);
    (*(s32(**)(void *, void *, s32)) memcpySlot)(header.gameId, title, 0x10);
    header.iconPalette = palette;
    header.saveSize = SAVE_SIZE;
    header.iconData = icon;
    header.iconSpeed = header.iconCount = 1;
    header.visual = visual;
    header.save = gSaveImageData;
    header.visualType = 0;
    if (BackupFileSize(1, 0, SAVE_SIZE) == 0xFFFFFF00) {
        return 0xFFFFFF00;
    }
    result = BackupFileMake(gSaveFileBuffer, &header);
    if (result >= 0) {
        status = McSaveStartDated(port, path, gSaveFileBuffer, result);
        if (status == 0) {
            gMcOperation = 2;
        }
        return status;
    }
    return result;
}

void SaveFileDelete(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];

    SaveFileName(file, name);
    McDelete(port, name);
    gMcOperation = 4;
}

s32 SaveFileRead(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];
    s32 result;

    SaveFileName(file, name);
    result = mcGetFileSize(port, name);
    if (result <= 0) {
        return result;
    }
    result = McRead(port, name, gSaveFileBuffer);
    if (result != 0) {
        return result;
    }
    gMcOperation = 3;
    return 0;
}

s32 SaveFileAnalyze(void) {
    Info info;
    s32 result = mcAnalyzeSaveImage(&info, gSaveFileBuffer);

    if (result == 0) {
        gSaveImageData = info.size;
        return 0;
    }
    return result;
}

s32 SaveFileWrite(s32 arg0, s32 x, s32 y) {
    Color to;
    Color from;

    syRtcGetDate(&from);
    to.w = from.w;
    to.b2 = from.b2;
    to.b3 = from.b3;
    to.b4 = from.b4;
    to.b5 = from.b5;
    to.b6 = from.b6;
    to.b7 = from.b7;
    if (func_00253538(arg0, gSaveFileName, x, y, &to,
                                                               0x800000FF) != 0) {
        return -1;
    }
    return gMcOperation = 2;
}

s32 McCardSpaceGet(void) {
    volatile unsigned int new_var; /* matching quirk */
    ;
    return (long long) (McGetWork() + 0x14);
}

s32 McGetOperation(void) {
    return gMcOperation;
}
