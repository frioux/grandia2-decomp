/*
 * Saving and loading: the memory card's state machine, building the save data
 * from the game's state and putting it back, and the save screen's rows.
 */

#include "common.h"
#include "slots.h"
#include "card.h"
#include "field_camera.h"
#include "field_card.h"
#include "field_msg.h"
#include "field_text.h"
#include "save_file.h"
#include "sys_vars.h"

#define copy(to, from, size) (*(s32(**)(void *, void *, s32)) memcpySlot)(to, from, size)
#define BackupFileSize ((s32 (*)(s32, s32, s32)) * (s32 *) buCalcBackupFileSizeSlot)
#define BackupFileMake (*(s32(**)(void *, BackupHeader *)) buMakeBackupFileImageSlot)

#define SAVE_BUFFER_SIZE 0x2400
#define SAVE_LAMP_FRAMES 15 /* how long the card access animation stays */

/* the script flags the menu's scripts read */
#define FLAG_DEBUG_ENABLED 0x8C8
#define FLAG_CARD_BUSY 0x8D0

/* SaveRowTextDraw's id, where it is not a save's number */
#define SAVE_ROW_KIND 0xF000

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

extern CardPort *McGetWork(s32 port);
extern void McMount(s32 port);
extern void McUnmount(s32 port);
extern void McFormat(s32 port);
extern void McDelete(s32 port, char *name);
extern s32 McRead(s32 port, char *name, void *buffer);
extern s32 McSaveStartDated(s32 port, char *name, void *file, s32 size);
extern void MenuScreenFade(s32 out);
extern s32 MenuPickRandomMember(void);
extern void EvtScnrFlagSet(s32 flag, s32 value);
extern s32 PlayTimeSessionSeconds(void);
extern s32 MsgTextCopy(s32 id, u8 *to, s32 size);
extern f32 *PartyLeaderGetPosition(void);
extern void FieldMapRequest(s32 map, s32 entry);
extern s32 SaveTextLinesDraw(char *text);
extern void TextDrawSjisProportional(char *text, void *textures, s32 page, s32 width);
extern void FontCodeFromChar(u16 *wide, u16 *code);

extern CardPort *gMcWork;
extern s32 gMcOperation;
extern s32 gMcUpdateFrames; /* since the card was last busy */
extern s32 gMenuCardStep;
extern u8 gFieldMenuOpen;
extern s8 gDebugEnabled;
extern u16 gMenuPage;
extern u16 gFieldMap;
extern s32 gFieldProgramArg;
extern s16 gMsgBuiltinPending;
extern char gSaveFileNamePrefix[];
extern char gSaveGameName[];
extern u8 gMenuTextTexList[];
extern char *gMenuCardText[];
extern char *gMenuCardRowText[];         /* what the list says in place of a save */
extern s32 gMenuCardSaveEmpty;
extern SaveFile *gSaveImageData;  /* the save in memory */
extern void *gSaveFileBuffer;     /* the card file it is in */
extern u8 *gMenuCardIcons;        /* one per character, palette first */
extern SaveFile *gSaveNewImage;      /* where a new save is built */
extern u8 *gSaveVisual;            /* the picture that goes with it */

void SaveFileName(u8 number, char *out);
void SaveSlotsClear(void);

/* mounts a card, unless its last mount asked for too much room */
void SaveCardOpen(s32 port) {
    CardPort *card = McGetWork(port);

    if (card->workSize > 0xDFFF) {
        card->ready = 0;
        card->workSize = 0;
        card->fileCount = 0;
        return;
    }
    McMount(port);
    SaveSlotsClear();
    gMcOperation = MC_MOUNTING;
}

void SaveCardSwitchOut(s32 port) {
    McUnmount(port);
}

/* empty; called as the card screen opens or closes */
void SaveCardOpenStub(void) {
}

void SaveCardCloseStub(void) {
}

/* opens the save screen at the choice of a card */
void SaveScreenOpen(void) {
    gFieldMenuOpen = 1;
    gMenuCardStep = 1;
    gMenuPage = 0xE000;
    mcInit(0, 0, 0, 0);
    MenuScreenFade(1);
}

/* opens the save screen on one card's list */
void SaveScreenOpenWithCard(s32 port) {
    gFieldMenuOpen = 1;
    gMenuCardStep = 1;
    gMenuPage = 0xE800;
    SaveCardOpenStub();
    SaveCardOpen(port);
}

void SaveCardClose(s32 port) {
    SaveCardCloseStub();
    McUnmount(port);
}

/* follows the card's operation and keeps the access animation; once a frame */
void McUpdate(s32 port, s32 file) {
    char name[0x20];
    CardPort *card;

    gMcUpdateFrames++;
    card = McGetWork(port);
    EvtScnrFlagSet(FLAG_CARD_BUSY, 0);
    switch (gMcOperation) {
    case MC_SAVING:
        EvtScnrFlagSet(FLAG_CARD_BUSY, 1);
        break;
    case MC_LOADING:
        EvtScnrFlagSet(FLAG_CARD_BUSY, 1);
        break;
    case MC_DELETING:
        EvtScnrFlagSet(FLAG_CARD_BUSY, 1);
        break;
    case MC_MOUNTING:
        EvtScnrFlagSet(FLAG_CARD_BUSY, 1);
        break;
    case MC_DONE:
        break;
    case MC_FORMATTING:
        EvtScnrFlagSet(FLAG_CARD_BUSY, 1);
        break;
    }
    switch (gMcOperation) {
    case MC_SAVING:
    case MC_LOADING:
    case MC_DELETING:
    case MC_MOUNTING:
    case MC_FORMATTING:
        *(volatile s32 *)&vmsLcdFrame = 3;
        /* matching quirk: the loop keeps the store ahead of the call's set-up;
         * tried without it: inline setters, a volatile slot, the value in a variable */
        do {
            if (mcStat(port) == 0) {
                if (card->result == 0) {
                    vmsLcdFrame = 2;
                } else {
                    vmsLcdFrame = 1;
                }
                gMcUpdateFrames = 0;
            }
        } while (0);
        break;
    case MC_CONNECTED:
    case MC_DONE:
        if (vmsLcdFrame != 0) {
            if (gMcWork[port].ready != 1 || gMcWork[port].formatted != 1) {
                vmsLcdFrame = 0;
            }
        }
        break;
    }
    if (vmsLcdFrame == 1 || vmsLcdFrame == 2) {
        if (gMcUpdateFrames >= SAVE_LAMP_FRAMES) {
            if (port) {
                vmsLcdFrame = 0;
            } else {
                vmsLcdFrame = 0;
            }
        }
    }
    switch (gMcOperation) {
    case MC_IDLE:
        do { /* matching quirk: goes with the one above, for the registers of the two globals */
            if (card->ready != 0) {
                gMcOperation = MC_CONNECTED;
            }
        } while (0);
        break;
    case MC_CONNECTED:
        SaveFileName(file, name);
        if (card->ready == 0) {
            gMcOperation = MC_IDLE;
        }
        break;
    case MC_SAVING:
    case MC_LOADING:
    case MC_DELETING:
    case MC_MOUNTING:
    case MC_FORMATTING:
        if (mcStat(port) == 0) {
            gMcOperation = MC_DONE;
        }
        break;
    case MC_DONE:
        if (gMenuCardStep == 1) {
            gMenuCardStep = 2;
        }
        break;
    }
}

void SaveFileName(u8 number, char *out) {
    (*(void (**)(char *, char *, char *, s32))sprintfSlot)(out, STR_00244A90, gSaveFileNamePrefix, number);
}

/* fills in a save file from the state of the game */
void SaveGameBuild(SaveFile *file) {
    SaveStatus *data = gSaveData;
    f32 *pos;
    u32 i;
    s32 unused[16];
    u8 c;

    for (i = 0; i < sizeof(SaveFile); i++) {
        ((u8 *)file)[i] = 0;
    }
    for (i = 0; i < SAVE_NAME_SIZE; i++) {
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
    file->music = gMsgChannels[0].sound;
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
    file->gauge = data->gauge;
    file->compassZone = data->compassZone;
    EvtScnrFlagSet(FLAG_DEBUG_ENABLED, (u8) gDebugEnabled);
    copy(file->itemCount, data->itemCount, 0x400);
    copy(file->vars, data->vars, 0x100);
    copy(file->systemFlags, data->systemFlags, 0x20);
    copy(file->mapVars32, data->mapVars32, 0x20);
    copy(file->mapVars16, data->mapVars16, 0x10);
    copy(file->saveFlags, data->saveFlags, 0xA0);
    copy(file->varArea32, data->varArea32, 0x20);
    copy(file->varArea8, data->varArea8, 8);
    copy(file->varArea63C, data->varArea63C, 0x10);
    copy(file->varArea64C, data->varArea64C, 0x10);
    NO_TAIL_CALL();
}

/* puts back the state of the game from a save file */
void SaveGameApply(SaveFile *file) {
    SaveStatus *data = gSaveData;
    struct {
        f32 x, y, z;
    } pos; /* filled in, then not used */
    s32 on;
    s32 *flags;
    s32 i;

    data->playFrames = file->playFrames;
    if (data->playFrames > SAVE_FRAMES_MAX) {
        data->playFrames = SAVE_FRAMES_MAX;
    }
    gMsgBuiltinPending = file->music;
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
    /* the skill table starts with an empty set, which older saves kept too */
    if (file->skills[0].skill[0].skill == 0) {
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
    data->compassZone = file->compassZone;
    data->gauge = file->gauge;
    copy(data->itemCount, file->itemCount, 0x400);
    copy(data->vars, file->vars, 0x100);
    copy(data->systemFlags, file->systemFlags, 0x20);
    copy(data->mapVars32, file->mapVars32, 0x20);
    copy(data->mapVars16, file->mapVars16, 0x10);
    copy(data->saveFlags, file->saveFlags, 0xA0);
    copy(data->varArea32, file->varArea32, 0x20);
    copy(data->varArea8, file->varArea8, 8);
    copy(data->varArea63C, file->varArea63C, 0x10);
    copy(data->varArea64C, file->varArea64C, 0x10);
    if (!(gFieldProgramArg & 1)) {
        FieldMapRequest(*gSaveMapNumber, -1);
    }
    gDebugEnabled = EvtScnrFlagGet(FLAG_DEBUG_ENABLED);
}

/* whether either of the two names differs from the game's */
s32 SaveNameDiffers(SaveFile *file) {
    u8 *first = file->name;
    u8 *second = file->nameCopy;
    char *name = gSaveGameName;
    s32 differs = 0;
    u32 i;

    for (i = 0; i < SAVE_NAME_SIZE; i++) {
        if (first[i] ^ *name) {
            differs = 1;
        }
        if (second[i] ^ *name) {
            differs = 1;
        }
        name++;
    }
    return differs;
}

/* draws a save's place name, or with a kind in the id's top digit one of the
 * screen's messages */
void SaveRowTextDraw(s32 id, s32 row) {
    TextRender line;
    s32 page = row & 0xF;
    CardSummary *save = gMenuSaveList;

    save += id;
    line.texture = gMenuTextTexList;
    line.page = page;
    line.width = 0x200;
    line.height = 0x18;
    line.x = 0;
    line.y = 0;
    line.stride = TEXT_STRIDE;
    switch (id & SAVE_ROW_KIND) {
    case 0x1000:
        SaveTextLinesDraw(gMenuCardRowText[0]);
        break;
    case 0x2000:
        SaveTextLinesDraw(gMenuCardRowText[1]);
        break;
    case 0x3000:
        TextDrawSjisProportional(gMenuCardRowText[2], gMenuTextTexList, page, 0x200);
        break;
    case 0x4000:
        TextDrawSjisProportional(gMenuCardRowText[3], gMenuTextTexList, page, 0x200);
        break;
    case 0x5000:
        TextDrawSjisProportional(gMenuCardRowText[4], gMenuTextTexList, page, 0x200);
        break;
    case 0x6000:
        SaveTextLinesDraw(gMenuCardRowText[5]);
        TextDrawSjisProportional(gMenuCardText[18], gMenuTextTexList, 11, 0x80);
        break;
    case 0x7000:
        SaveTextLinesDraw(gMenuCardRowText[6]);
        TextDrawSjisProportional(gMenuCardText[18], gMenuTextTexList, 11, 0x80);
        break;
    case 0x8000:
        SaveTextLinesDraw(gMenuCardRowText[7]);
        break;
    case 0x9000:
        TextDrawSjisProportional(gMenuCardRowText[8], gMenuTextTexList, page, 0x200);
        TextDrawSjisProportional(gMenuCardText[18], gMenuTextTexList, 11, 0x80);
        break;
    case 0xA000:
        SaveTextLinesDraw(gMenuCardRowText[10]);
        TextDrawSjisProportional(gMenuCardText[18], gMenuTextTexList, 11, 0x80);
        break;
    case 0xB000:
        SaveTextLinesDraw(gMenuCardText[14]);
        TextDrawSjisProportional(gMenuCardText[18], gMenuTextTexList, 11, 0x80);
        break;
    default:
        line.width = 0x1B0;
        line.text = save->name;
        TextRenderSjisString(&line, 0x20);
        break;
    }
}

/* draws the question or message of a step of saving */
void SaveMessageDraw(s32 kind) {
    TextRect line; /* filled in, then not used */

    line.texture = gMenuTextTexList;
    line.height = 0x18;
    line.page = 0;
    line.width = 0x200;
    line.x = 0;
    line.stride = TEXT_STRIDE;
    line.y = 0;
    switch (kind) {
    case 0:
        SaveTextLinesDraw(gMenuCardText[15]);
        break;
    case 1:
        if (gMenuCardSaveEmpty != 0) {
            SaveTextLinesDraw(gMenuCardText[22]);
        } else {
            SaveTextLinesDraw(gMenuCardText[16]);
        }
        break;
    case 2:
        SaveTextLinesDraw(gMenuCardText[17]);
        break;
    case 3:
        SaveTextLinesDraw(gMenuCardText[20]);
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

/* empties the list of saves */
void SaveSlotsClear(void) {
    CardSummary *list = gMenuSaveList;

    if (gDebugEnabled != 0) {
        memset(list, 0, CARD_DEBUG_SAVES * sizeof(CardSummary));
        return;
    }
    memset(list, 0, CARD_SAVES * sizeof(CardSummary));
}

/* reads the list's entry of save `file` out of the loaded save */
void SaveSlotRead(s32 port, s32 file) {
    CardSummary *save = gMenuSaveList;
    s32 i;

    save += file;
    switch (save->state) {
    case 0:
        if (SaveNameDiffers(gSaveImageData) == 0) {
            for (i = 0; i < 0x20; i++) {
                save->name[i] = 0;
            }
            copy(save->name, gSaveImageData->place, 0x20);
            save->playFrames = gSaveImageData->playFrames;
            save->members = gSaveImageData->systemFlags[0];
            save->away = gSaveImageData->systemFlags[10];
            for (i = 0; i < 8; i++) {
                save->levels[i] = gSaveImageData->members[i].level;
            }
        } else {
            save->state = CARD_ERR_OTHER_GAME;
        }
        break;
    case CARD_ERR_NO_CARD:
        SaveRowTextDraw(file + 0x1000, 0);
        break;
    case CARD_ERR_DISCONNECTED:
        SaveRowTextDraw(file + 0x2000, 0);
        break;
    }
    (*(void (**)(void *, s32, s32))memsetSlot)(gSaveFileBuffer, 0, SAVE_BUFFER_SIZE);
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
    CardDiskInfo info;

    gMcOperation = MC_FORMATTING;
    if ((*(s32 (**)(s32, CardDiskInfo *))mcGetDiskInfoSlot)(port, &info) != CARD_ERR_DISCONNECTED) {
        return 0;
    }
    McFormat(port);
    return 0;
}

/* starts writing a save file: its comment comes from the save's own title */
u32 SaveFileWriteStart(s32 port, s32 file) {
    BackupHeader header;
    char gameId[0x10];
    char path[0x20];
    char comment[0x30];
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

    (*(void (**)(void *, s32, s32))memsetSlot)(gameId, 0, 0x10);
    (*(void (**)(void *, s32, s32))memsetSlot)(&header, 0, 0x60);
    (*(void (**)(void *, s32, s32))memsetSlot)(comment, 0, 0x22);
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
    gSaveImageData->icon = member;
    text = gSaveImageData->place;
    (*(s32(**)(void *, char *))strcpySlot)(comment, STR_00244AD8);
    do {
        /* the message font's codes: one byte, or a low byte before the high one */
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
            if ((u32)(wide - 0x81) < 0x1F || (u32)(wide - 0xE0) < 0x1D) {
                comment[length++] = wide >> 8;
                comment[length++] = wide;
            } else {
                comment[length++] = wide;
            }
        }
        if (length >= 0x20) {
            break;
        }
    } while (text[0] >= 0x20);
    (*(void (**)(void *, char *))strcpySlot)(header.vmsComment, STR_00244AE8);
    (*(s32(**)(void *, char *))strcpySlot)(header.bootComment, comment);
    (*(s32(**)(void *, void *, s32))memcpySlot)(header.gameId, gameId, 0x10);
    header.iconPalette = palette;
    header.saveSize = sizeof(SaveFile);
    header.iconData = icon;
    header.iconSpeed = header.iconCount = 1;
    header.visual = visual;
    header.save = gSaveImageData;
    header.visualType = 0;
    if (BackupFileSize(1, 0, sizeof(SaveFile)) == 0xFFFFFF00) {
        return 0xFFFFFF00;
    }
    result = BackupFileMake(gSaveFileBuffer, &header);
    if (result >= 0) {
        status = McSaveStartDated(port, path, gSaveFileBuffer, result);
        if (status == 0) {
            gMcOperation = MC_SAVING;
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
    gMcOperation = MC_DELETING;
}

/* starts reading a save file into the buffer */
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
    gMcOperation = MC_LOADING;
    return 0;
}

/* finds the save inside the card file that was read */
s32 SaveFileAnalyze(void) {
    SaveImageInfo info;
    s32 result = mcAnalyzeSaveImage(&info, gSaveFileBuffer);

    if (result == 0) {
        gSaveImageData = (SaveFile *)info.contents;
        return 0;
    }
    return result;
}

/* formats the card, dated with the clock's time (the title's CardFormat) */
s32 SaveFileWrite(s32 port, s32 x, s32 y) {
    CardDate to;
    CardDate from;

    syRtcGetDate(&from);
    to.year = from.year;
    to.month = from.month;
    to.day = from.day;
    to.hour = from.hour;
    to.minute = from.minute;
    to.second = from.second;
    to.pad7 = from.pad7;
    if (func_00253538(port, STR_00244AF8, x, y, &to, 0x800000FF) != 0) {
        return -1;
    }
    return gMcOperation = MC_SAVING;
}

CardDiskInfo *McCardSpaceGet(s32 port) {
    /* the original frame has 16 bytes of locals */
    s32 unused[4] __attribute__((unused));

    return &McGetWork(port)->diskInfo;
}

s32 McGetOperation(void) {
    return gMcOperation;
}
