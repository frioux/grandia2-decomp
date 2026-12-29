/*
 * The memory card: the port records, the card library's callbacks, mounting,
 * file names and the screen's messages.
 */
#include "common.h"
#include "slots.h"
#include "card.h"
#include "text.h"

extern CardPort *gCardPorts;
extern s32 gCardInitResult; /* what mcInit returned */
extern s32 gCardState;
extern s32 gCardMessageRows;
extern u8 gCardPortShown;
extern u8 titleCardTextTexList[];
extern volatile s32 gTitleWorkBuffer;
extern u8 *gCardBuffers; /* one allocation, divided into the three below */
extern u8 *gCardFileList;
extern u8 *gCardSaveImage;
extern u8 *gCardSpareBuffer;             /* the rest of gCardBuffers: set, never read */
extern u8 *gCardSpareBuffer2;

extern void *TitleHeapAlloc(s32 size);
extern void TitleHeapFree(void *block);
void CardSetCallbacks(void);
s32 CardOperationCallback(s32 port, s32 operation, s32 result);
s32 CardProgressCallback(s32 port, s32 operation, s32 count, s32 max);
void CardClearFileList(void);
s32 CardClearPort(s32 port);

void TitleRetryWait(void) {
    njWaitVSync();
}

void CardInit(void) {
    void *block;

    gCardPorts = block = TitleHeapAlloc(CARD_PORTS * sizeof(CardPort));
    (*(void (**)(void *, s32, s32))memsetSlot)(gCardPorts, 0, CARD_PORTS * sizeof(CardPort));
    gCardInitResult = (*(s32 (**)(s32, s32, s32, s32 (*)(s32)))mcInitSlot)(0x7A, 0xFF, 0, (s32 (*)(s32))CardSetCallbacks);
}

void CardExit(void) {
    TitleHeapFree(gCardPorts);
    while (mcCheckSync() != 0) {
    }
}

CardPort *CardGetPort(s32 port) {
    return &gCardPorts[port];
}

/* reads a whole file into `buffer`; -1 if it has no size */
s32 CardLoadFile(s32 port, s32 name, s32 buffer) {
    s32 size;
    s32 result;

    size = (*(s32 (**)())mcGetFileSizeSlot)();
    result = -1;
    if (size > 0) {
        result = mcReadStart(port, name, buffer, size);
    }
    return result;
}

/* saves with the clock's time on the file */
void CardSaveFile(s32 port, s32 name, s32 data, s32 size) {
    CardDate stamp;
    CardDate copy;
    syRtcGetDate(&stamp);
    copy.month = stamp.month;
    copy.day = stamp.day;
    copy.hour = stamp.hour;
    copy.minute = stamp.minute;
    copy.second = stamp.second;
    copy.pad7 = stamp.pad7;
    copy.year = stamp.year;
    (*(s32 (**)(s32, s32, s32, s32, CardDate *, u32))mcSaveStartSlot)(port, name, data, size, &copy, 0x80000000);
}

/* passes the port and the file's name on to the library */
void CardDeleteFile(void) {
    mcDeleteFile();
}

/* mounts the port into the work buffer, which the card library asked for */
void CardMount(s32 port) {
    CardPort *card = &gCardPorts[port];

    if (gCardPorts[port].workArea == 0) {
        if (card->workSize != 0) {
            s32 work = gTitleWorkBuffer;

            gCardPorts[port].workArea = work;
            (*(s32 (**)(s32, s32, s32, s32))memsetSlot)(work, 0, card->workSize, work);
            mcMount(port, card->workArea, card->workSize);
        } else {
            card->workArea = 0;
        }
    }
}

s32 CardUnmount(s32 port) {
    CardPort *card = &gCardPorts[port];

    if (card->workArea != 0 && mcStat(port) == 0) {
        mcUnmount(port);
        card->workArea = 0;
        return CardClearPort(port);
    }
}

/* forgets the port; no value is returned, whatever the callers make of it */
s32 CardClearPort(s32 port) {
    s32 (*clear)(void *, s32, s32);
    CardPort *card = &gCardPorts[port];

    card->progress = 0;
    card->progressMax = 0;
    card->operation = 0;
    card->connected = 0;
    card->formatted = 0;
    clear = (s32 (*)(void *, s32, s32))*(s32 *)memsetSlot; /* matching quirk: memset read through an s32 */
    card->workArea = 0;
    clear(&card->diskInfo, 0, sizeof(CardDiskInfo));
}

char *CardErrorName(s32 code) {
    switch (code) {
    case 0:
        return STR_0018CBB0;
    case -1:
        return STR_0018CBB8;
    case -256:
        return STR_0018CBC0;
    case -127:
        return STR_0018CBD8;
    case -125:
        return STR_0018CBE8;
    case -255:
        return STR_0018CBF8;
        return STR_0018CC00;    /* never reached, but its text is in the file */
    case -253:
        return STR_0018CC08;
    case -252:
        return STR_0018CC18;
    case -251:
        return STR_0018CC28;
    case -250:
        return STR_0018CC38;
    case -249:
        return STR_0018CC48;
    case -248:
        return STR_0018CC58;
    case -247:
        return STR_0018CC68;
    case -245:
        return STR_0018CC80;
    case -240:
        return STR_0018CC90;
    default:
        return STR_0018CCA0;
    }
}

char *CardOperationName(s32 operation) {
    switch (operation) {
    case 1:
        return STR_0018CCB0;
    case 2:
        return STR_0018CCC0;
    case 3:
        return STR_0018CCD0;
    case 7:
        return STR_0018CCE0;
    case 11:
        return STR_0018CCF0;
    case 12:
        return STR_0018CD00;
    default:
        return STR_0018CD10;
    }
}

void CardSetCallbacks(void) {
    mcSetCompleteCallback((s32 *)CardOperationCallback);
    mcSetProgressCallback((s32 *)CardProgressCallback);
}

/* the card library's operation numbers, as far as they are told apart here */
#define CARD_OP_CONNECTED 1
#define CARD_OP_REMOVED 2
#define CARD_OP_WORK_SIZE 0x12

s32 CardOperationCallback(s32 port, s32 operation, s32 result) {
    CardPort *card = &gCardPorts[port];

    switch (operation) {
    case CARD_OP_WORK_SIZE:
        card->ready = 1;
        card->workSize = (result << 9) + 0x20;
        card->fileCount = result;
        break;
    case CARD_OP_CONNECTED:
        if (result == 0) {
            card->connected = operation;
            if ((*(s32 (**)(s32, void *))mcGetDiskInfoSlot)(port, &card->diskInfo) == 0) {
                card->formatted = operation;
            } else {
                card->formatted = 0;
            }
            card->result = 0;
        } else {
            card->formatted = 0;
            card->result = 0xFFFFFF03;
        }
        break;
    case CARD_OP_REMOVED:
        if (card->workArea != 0) {
            card->workArea = 0;
        }
        CardClearPort(port);
        card->ready = 0;
        break;
    default:
        card->result = result;
        ((s32 (*)(s32, void *))*(s32 *)mcGetDiskInfoSlot)(port, &card->diskInfo);
        break;
    }
    card->operation = 0;
    return 0;
}

s32 CardProgressCallback(s32 port, s32 operation, s32 count, s32 max) {
    CardPort *card = &gCardPorts[port];

    card->progress = count;
    card->progressMax = max;
    card->operation = operation;
    return 0;
}

/* draws a message line by line into the text textures, "%d" becoming the port's number; returns the lines */
s32 CardDrawMessage(u8 *text) {
    u8 line[0x40];
    u8 *out = line;
    s32 row = 0;
    while (*text != 0) {
        if (((s8) (*text)) == '\n') {
            *out = 0;
            TextDrawSjisProportional(line, titleCardTextTexList, row + 4, 0x200);
            row += 1;
            out = line;
            text++;
        } else if ((((s8) (*text)) == '%') && (((s8) text[1]) == 'd')) {
            text += 2;
            *out = gCardPortShown + '1';
            out++;
        } else {
            *out = *text;
            text++;
            out++;
        }
    }
    *out = 0;
    TextDrawSjisProportional(line, titleCardTextTexList, row + 4, 0x200);
    row++;
    gCardMessageRows = row;
    return row;
}

void CardStartMount(s32 port) {
    CardPort *card = CardGetPort(port);

    if (card->workSize > 0xDFFF) {
        card->ready = 0;
        card->workSize = 0;
        card->fileCount = 0;
        return;
    }
    CardMount(port);
    CardClearFileList();
    gCardState = CARD_MOUNTING;
}

void CardClosePort(s32 port) {
    CardUnmount(port);
}

void CardAllocBuffers(void) {
    gCardBuffers = TitleHeapAlloc(0xC000);
    (*(void *(**)(void *, s32, s32))memsetSlot)(gCardBuffers, 0, 0xC000);
    {
        u8 *p = gCardBuffers;

        gCardFileList = p;
        p += 0x568;
        gCardSaveImage = p;
        p += 0x2404;
        gCardSpareBuffer = p;
        p += 0xE88;
        gCardSpareBuffer2 = p;
    }
}

void CardFreeBuffers(void) {
    TitleHeapFree(gCardBuffers);
}

void CardFreeAndUnmount(s32 port) {
    CardFreeBuffers();
    CardUnmount(port);
}
