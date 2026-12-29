/* The memory card, and drawing the save screen's text. */
#include "common.h"
#include "slots.h"
#include "field_stream.h"
#include "card.h"

typedef CardDate Stamp; /* what mcSaveStart is declared with in slots.h */

extern s32 gMcInitResult;
extern volatile s32 gMcMountArea;
extern char gMcErrorText0[];
extern char gMcErrorTextN1[];
extern char gMcErrorTextN100[];
extern char gMcErrorTextN7F[];
extern char gMcErrorTextN7D[];
extern char gMcErrorTextNFF[];
extern char gMcErrorTextNFD[];
extern char gMcErrorTextNFC[];
extern char gMcErrorTextNFB[];
extern char gMcErrorTextNFA[];
extern char gMcErrorTextNF9[];
extern char gMcErrorTextNF8[];
extern char gMcErrorTextNF7[];
extern char gMcErrorTextNF5[];
extern char gMcErrorTextNF0[];
extern char gMcErrorTextUnknown[];
extern s32 gMenuCellColumnCount;
extern u8 gMenuCardPort;
extern u8 gMenuTextTexList[];
extern void TextDrawSjisProportional(s8 *, u8 *, s32, s32);

void McCallbacksInit(void);
s32 McWorkReset(s32 slot);
s32 McEventCallback(s32 slot, s32 command, s32 value);
s32 McProgressCallback(s32 slot, s32 what, s32 done, s32 total);

void McInit(void) {
    (*(s32 (**)(u8 *, s32, s32)) memsetSlot)(gMcWork, 0, 0xB8);
    gMcInitResult = (*(s32 (**)(s32, s32, s32, void (*)(void))) mcInitSlot)(0x7A, 0xFF, 0, McCallbacksInit);
}

void McSyncWait(void) {
    do {

    } while (mcCheckSync() != 0);
}

FieldStream *McGetWork(s32 slot) {
    return &gMcWork[slot];
}

s32 McRead(s32 slot, s32 name, s32 data) {
    s32 size = (*(s32 (**)(void))mcGetFileSizeSlot)();
    s32 result = -1;

    if (size > 0) {
        result = mcReadStart(slot, name, data, size);
    }
    return result;
}

void McSaveStartDated(s32 a, s32 b, s32 c, s32 d) {
    CardDate stamp;
    CardDate copy;
    (*((void (**)(CardDate *)) syRtcGetDateSlot))(&stamp);
    copy.month = stamp.month;
    copy.day = stamp.day;
    copy.hour = stamp.hour;
    copy.minute = stamp.minute;
    copy.second = stamp.second;
    copy.pad7 = stamp.pad7;
    copy.year = stamp.year;
    mcSaveStart(a, b, c, d, &copy, 0x80000000);
}

void McDelete(void) {
    mcDeleteFile();
}

void McMount(s32 slot) {
    FieldStream *stream = &gMcWork[slot];

    if (stream->buffer == NULL) {
        s32 size = stream->bufferSize;

        if (size != 0) {
            s32 buffer = gMcMountArea;

            stream->buffer = (void *)buffer;
            (*(s32 (**)(s32, s32, s32, s32))memsetSlot)(buffer, 0, size, buffer);
            (*(s32 (**)(s32, void *, s32))mcMountSlot)(slot, stream->buffer, stream->bufferSize);
        } else {
            stream->buffer = NULL;
        }
    }
}

s32 McUnmount(s32 slot) {
    FieldStream *stream = &gMcWork[slot];

    if (stream->buffer != NULL && mcStat(slot) == 0) {
        mcUnmount(slot);
        stream->buffer = NULL;
        return McWorkReset(slot);
    }
}

/* matching quirk: declared to return a value it never sets; McUnmount returns it */
s32 McWorkReset(s32 slot) {
    FieldStream *stream = &gMcWork[slot];

    stream->progress = 0;
    stream->total = 0;
    stream->working = 0;
    stream->command = 0;
    stream->done = 0;
    stream->buffer = NULL;
    ((s32 (*)(void *, s32, s32))*(s32 *)memsetSlot)(stream->status, 0, sizeof(stream->status));
}

/* The text for a result code. */
char *McErrorString(s32 code) {
    switch (code) {
    case 0:
        return gMcErrorText0;
    case -1:
        return gMcErrorTextN1;
    case -0x100:
        return gMcErrorTextN100;
    case -0x7F:
        return gMcErrorTextN7F;
    case -0x7D:
        return gMcErrorTextN7D;
    case -0xFF:
        return gMcErrorTextNFF;
    case -0xFD:
        return gMcErrorTextNFD;
    case -0xFC:
        return gMcErrorTextNFC;
    case -0xFB:
        return gMcErrorTextNFB;
    case -0xFA:
        return gMcErrorTextNFA;
    case -0xF9:
        return gMcErrorTextNF9;
    case -0xF8:
        return gMcErrorTextNF8;
    case -0xF7:
        return gMcErrorTextNF7;
    case -0xF5:
        return gMcErrorTextNF5;
    case -0xF0:
        return gMcErrorTextNF0;
    default:
        return gMcErrorTextUnknown;
    }
}

s32 *McOperationName(s32 operation) {
    switch (operation) {
    case MC_DONE_MOUNT:
        return STR_00244960;
    case MC_DONE_REMOVED:
        return STR_00244970;
    case MC_DONE_FORMAT:
        return STR_00244980;
    case 7:
        return STR_00244990;
    case MC_DONE_READ:
        return STR_002449A0;
    case MC_DONE_SAVE:
        return STR_002449B0;
    default:
        return STR_002449C0;
    }
}

void McCallbacksInit(void) {
    mcSetCompleteCallback(&McEventCallback);
    mcSetProgressCallback(&McProgressCallback);
}

s32 McEventCallback(s32 slot, s32 command, s32 value) {
    FieldStream *stream = &gMcWork[slot];

    switch (command) {
    case 18:
        stream->open = 1;
        stream->bufferSize = (value << 9) + 0x20;
        stream->sectors = value;
        break;
    case MC_DONE_MOUNT:
        if (value == 0) {
            stream->command = command;
            if (mcGetDiskInfo(slot, stream->status) == 0) {
                stream->done = command;
            }
            stream->value = 0;
        }
        break;
    case MC_DONE_REMOVED:
        if (stream->buffer != NULL) {
            stream->buffer = NULL;
        }
        McWorkReset(slot);
        stream->open = 0;
        break;
    default:
        mcGetDiskInfo(slot, stream->status);
        stream->value = value;
        break;
    }
    stream->working = 0;
    return 0;
}

s32 McProgressCallback(s32 slot, s32 what, s32 done, s32 total) {
    FieldStream *stream = &gMcWork[slot];

    stream->progress = total >= done ? done : total;
    stream->total = total;
    stream->working = what;
    return 0;
}

void McFormat(s32 slot) {
    mcFormatStart(slot, 0, 0, 0, 0);
}

/* draws a menu text line by line, putting the chosen number at each "%d" */
s32 SaveTextLinesDraw(u8 *text) {
    s8 line[0x40];
    s8 *out;
    s32 lines;
    u8 c;
    u8 ch;

    c = *text;
    lines = 0; /* matching quirk: between c and its copy */
    ch = c;
    out = line;
    for (; ch != 0; c = ch = *text) {
        if ((s8)ch == '\n') {
            *out = 0;
            TextDrawSjisProportional(line, gMenuTextTexList, lines, 0x200);
            text++;
            lines++;
            out = line;
        } else {
            if ((s8)ch == '%' && ((s8 *)text)[1] == 'd') {
                text += 2;
                *out = gMenuCardPort + '1';
            } else {
                *out = c;
                text++;
            }
            out++;
        }
    }
    *out = 0;
    TextDrawSjisProportional(line, gMenuTextTexList, lines, 0x200);
    lines++;
    gMenuCellColumnCount = lines;
    return lines;
}
