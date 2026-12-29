/*
 * The memory card's save files: the screen's per-frame state (gCardState), the
 * file names, the list of files and their summaries, loading and formatting.
 */
#include "common.h"
#include "slots.h"
#include "sys_vars.h"
#include "card.h"
#include "text.h"

extern u32 gCardState;
extern CardPort *gCardPorts;
extern s32 gCardScreenPhase;
extern s32 gCardLampFrames; /* how long the card access animation has shown */
extern s32 gTitleDebugMenu;
extern CardSummary *gCardFileList;
extern s32 gCardSaveImage;
extern CardSaveContents *gCardSaveContents;
extern s32 gTitleSaveData;
extern u8 titleCardTextTexList[];
/* the screen's messages */
extern char *gCardKindMessage0Text;
extern char *gCardKindMessage1Text;
extern char *gCardKindMessage2Text;
extern char *gCardFooterText;
extern char *gCardKindMessage3Text;
extern char *gCardRowMessage1000Text;
extern char *gCardRowMessage2000Text;
extern char *gCardRowMessage3000Text;
extern char *gCardRowMessage4000Text;
extern char *gCardRowMessage5000Text;
extern char *gCardRowMessage6000Text;
extern char *gCardRowMessage7000Text;
extern char *gCardRowMessage8000Text;
extern char *gCardRowMessage9000Text;

extern char gCardFileNamePrefix[]; /* the save files' product code */
extern char gCardGameName[]; /* the game's name in a save file */
extern char gCardFileNameFormat[]; /* the format of a save file's name */
extern char gCardFormatFileName[]; /* the volume name a formatted card gets */

extern CardPort *CardGetPort(s32 port);
extern void CardClosePort(s32 port);
extern s32 CardDrawMessage();
extern s32 CardLoadFile(s32 port, char *name, s32 buffer);
extern void CardDeleteFile(s32 port, void *name);
void CardFileName(u8 number, char *name);

extern void TextRenderSjisString();
extern void TextDrawSjisProportional();

/* follows the card's operation and keeps the access animation; once a frame */
void CardUpdate(s32 port, s32 file) {
    char name[0x20];
    CardPort *card;
    s32 value;

    gCardLampFrames++;
    card = CardGetPort(port);
    switch (gCardState) {
    case CARD_FORMATTING:
    case CARD_LOADING:
    case CARD_DELETING:
    case CARD_MOUNTING:
        value = 3; /* matching quirk */
        vmsLcdFrame = value;
__asm__ volatile("" : : : "$2");
        if (mcStat(port) == 0) {
            if (card->result == 0) {
                vmsLcdFrame = 2;
            } else {
                vmsLcdFrame = 1;
            }
            gCardLampFrames = 0;
        }
        break;
    case CARD_CONNECTED:
    case CARD_DONE:
        if (vmsLcdFrame != 0) {
            if (gCardPorts[port].ready != 1 || gCardPorts[port].formatted != gCardPorts[port].ready) {
                vmsLcdFrame = 0;
            }
        }
        break;
    }
    value = vmsLcdFrame;
    if ((u32)(value - 1) < 2 && gCardLampFrames >= 0xF) {
        vmsLcdFrame = 0;
    }
    switch (gCardState) {
    case CARD_IDLE:
        if (card->ready != 0) {
            gCardState = CARD_CONNECTED;
        }
        break;
    case CARD_CONNECTED:
        CardFileName(file & 0xFF, name);
        if (card->ready == 0) {
            gCardState = CARD_IDLE;
        }
        break;
    case CARD_FORMATTING:
    case CARD_LOADING:
    case CARD_DELETING:
    case CARD_MOUNTING:
        if (mcStat(port) == 0) {
            gCardState = CARD_DONE;
        }
        break;
    case CARD_DONE:
        if (gCardScreenPhase == 1) {
            gCardScreenPhase = 2;
        }
        break;
    }
}

void CardFileName(u8 number, char *name) {
    (*(void (**)(char *, char *, char *, s32))sprintfSlot)(name, gCardFileNameFormat, gCardFileNamePrefix, number);
}

void CardSetSaveData(s32 data) {
    (*(s32 (**)(s32, s32, s32))memcpySlot)(gTitleSaveData, data, CARD_SAVE_DATA_SIZE);
}

/* whether either of the two names differs from the game's */
s32 CardWrongGameName(u8 *data) {
    u8 *second = data + 0xE74;
    char *name = gCardGameName;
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

void CardDrawRow(s32 which, s32 row) {
    TextRender line;
    CardSummary *summary = gCardFileList;
    s32 y = (row & 0xF) + 4;
    s32 kind = which & 0xF000;
    summary = gCardFileList; /* matching quirk */
    summary += which;
    line.texture = titleCardTextTexList;
    line.page = y;
    line.width = 0x200;
    line.height = 0x18;
    line.x = 0;
    line.y = 0;
    line.stride = 0x200;
    switch (kind) {
        case 0x1000:
            CardDrawMessage(gCardRowMessage1000Text);
            break;
        case 0x2000:
            CardDrawMessage(gCardRowMessage2000Text);
            break;
        case 0x3000:
            TextDrawSjisProportional(gCardRowMessage3000Text, titleCardTextTexList, y, 0x200);
            break;
        case 0x4000:
            TextDrawSjisProportional(gCardRowMessage4000Text, titleCardTextTexList, y, 0x200);
            break;
        case 0x5000:
            TextDrawSjisProportional(gCardRowMessage5000Text, titleCardTextTexList, y, 0x200);
            break;
        case 0x6000:
            TextDrawSjisProportional(gCardRowMessage6000Text, titleCardTextTexList, y, 0x200);
            TextDrawSjisProportional(gCardFooterText, titleCardTextTexList, 0xF, 0x80);
            break;
        case 0x7000:
            CardDrawMessage(gCardRowMessage7000Text);
            TextDrawSjisProportional(gCardFooterText, titleCardTextTexList, 0xF, 0x80);
            break;
        case 0x8000:
            CardDrawMessage(gCardRowMessage8000Text);
            break;
        case 0x9000:
            TextDrawSjisProportional(gCardRowMessage9000Text, titleCardTextTexList, y, 0x200);
            TextDrawSjisProportional(gCardFooterText, titleCardTextTexList, 0xF, 0x80);
            break;
        default:
            line.width = 0x1B0;
            line.text = summary->name;
            TextRenderSjisString(&line, 0x20);
            break;
    }
}

void CardShowMessage(s32 kind) {
    TextRender info; /* filled in, then not used */

    info.texture = titleCardTextTexList;
    info.page = 4;
    info.width = 0x200;
    info.height = 0x18;
    info.x = 0;
    info.y = 0;
    info.stride = 0x200;

    switch (kind) {
    case 0:
        CardDrawMessage(gCardKindMessage0Text);
        break;
    case 1:
        CardDrawMessage(gCardKindMessage1Text);
        break;
    case 2:
        CardDrawMessage(gCardKindMessage2Text);
        break;
    case 3:
        CardDrawMessage(gCardKindMessage3Text);
        break;
    }
}

void CardClearFileList(void) {
    s32 list;

    list = (s32)gCardFileList;
    if (gTitleDebugMenu != 0) {
        (*(s32 (**)(s32, s32, s32))memsetSlot)(list, 0, CARD_DEBUG_SAVES * sizeof(CardSummary));
        return;
    }
    (*(s32 (**)())memsetSlot)(list, 0, CARD_SAVES * sizeof(CardSummary));
}

/* reads the list's entry of save file `slot` out of the loaded save image */
void CardReadSlotSummary(s32 unused, s32 slot) {
    CardSummary *s = gCardFileList;
    s32 i;

    s += slot;
    switch (s->state) {
        case 0:
            if (CardWrongGameName(gCardSaveContents) == 0) {
            for (i = 0; i < 0x20; i++) {
                s->name[i] = 0;
            }
            (*(void (**)(char *, char *, s32))memcpySlot)(s->name, gCardSaveContents->name, 0x20);
            s->playFrames = gCardSaveContents->playFrames;
            s->members = gCardSaveContents->members;
            s->away = gCardSaveContents->away;
            for (i = 0; i < 8; i++) {
                s->levels[i] = gCardSaveContents->party[i].level;
            }
        } else {
            s->state = -0xBF;
        }
            break;
        case -255:
            CardDrawRow(slot + 0x1000, 0);
            break;
        case -253:
            CardDrawRow(slot + 0x2000, 0);
            break;
    }
    (*((void (**)(s32, s32, s32)) memsetSlot))(gCardSaveImage, 0, 0x2400);
}

void CardDrawKindMessage(s32 kind) {
    switch (kind) {
    case 1:
        CardDrawRow(0x6000, 0);
        break;
    case 2:
        CardDrawRow(0x7000, 0);
        break;
    case 3:
        CardDrawRow(0x9000, 0);
        break;
    }
}

void CardDeleteSlot(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];

    CardFileName(file & 0xFF, name);
    CardDeleteFile(port, name);
    gCardState = CARD_DELETING;
}

s32 CardLoadSlot(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];
    s32 result;

    CardFileName(file, name);
    result = mcGetFileSize(port, name);
    if (result <= 0) {
        return result;
    }
    result = CardLoadFile(port, name, gCardSaveImage);
    if (result != 0) {
        return result;
    }
    gCardState = CARD_LOADING;
    return 0;
}

/* the card library's answer to mcAnalyzeSaveImage */
typedef struct {
    u8 pad0[0x58];
    s32 contents;
} SaveImageInfo;

s32 CardAnalyzeSaveSize(void) {
    SaveImageInfo info;
    s32 result = (*(s32 (**)(SaveImageInfo *, s32))mcAnalyzeSaveImageSlot)(&info, gCardSaveImage);

    if (result == 0) {
        gCardSaveContents = (CardSaveContents *)info.contents;
        return 0;
    }
    return result;
}

/* formats the card, dated with the clock's time */
s32 CardFormat(s32 port, s32 x, s32 y) {
    CardDate to;
    CardDate from;

    (*(void (**)(CardDate *))syRtcGetDateSlot)(&from);
    to.year = from.year;
    to.month = from.month;
    to.day = from.day;
    to.hour = from.hour;
    to.minute = from.minute;
    to.second = from.second;
    to.pad7 = from.pad7;
    if ((*(s32 (**)(s32, char *, s32, s32, CardDate *, u32))func_00253538Slot)(port, gCardFormatFileName, x, y, &to,
                                                               0x800000FF) != 0) {
        return -1;
    }
    return gCardState = CARD_FORMATTING;
}

CardDiskInfo *CardPortInfo(s32 port) {
    /* the original frame has 16 bytes of locals */
    s32 unused[4] __attribute__((unused));

    return &CardGetPort(port)->diskInfo;
}

s32 CardGetState(void) {
    return gCardState;
}
