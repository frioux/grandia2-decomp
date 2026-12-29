/* The memory card, and drawing the save screen's text. */
#include "common.h"
#include "slots.h"
#include "field_stream.h"

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
} Stamp;

extern s32 gMcInitResult;
extern volatile s32 gMcMountArea;
extern char D_00244860[];
extern char D_00244868[];
extern char D_00244870[];
extern char D_00244888[];
extern char D_00244898[];
extern char D_002448A8[];
extern char D_002448B8[];
extern char D_002448C8[];
extern char D_002448D8[];
extern char D_002448E8[];
extern char D_002448F8[];
extern char D_00244908[];
extern char D_00244918[];
extern char D_00244930[];
extern char D_00244940[];
extern char D_00244950[];
extern s32 gMenuCellColumnCount;
extern u8 D_002372A4;
extern u8 gMenuTextTexList[];
extern void TextDrawSjisProportional(s8 *, u8 *, s32, s32);

void McCallbacksInit(void);
s32 McWorkReset(s32 slot);
s32 McEventCallback(s32 slot, s32 command, s32 value);
s32 McProgressCallback(s32 slot, s32 arg1, s32 a, s32 b);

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

s32 McRead(s32 arg0, s32 arg1, s32 arg2) {
    s32 size = (*(s32 (**)(void))mcGetFileSizeSlot)();
    s32 result = -1;

    if (size > 0) {
        result = mcReadStart(arg0, arg1, arg2, size);
    }
    return result;
}

void McSaveStartDated(s32 a, s32 b, s32 c, s32 d) {
    Stamp stamp;
    Stamp copy;
    (*((void (**)(Stamp *)) syRtcGetDateSlot))(&stamp);
    copy.unk2 = stamp.unk2;
    copy.unk3 = stamp.unk3;
    copy.unk4 = stamp.unk4;
    copy.unk5 = stamp.unk5;
    copy.unk6 = stamp.unk6;
    copy.unk7 = stamp.unk7;
    copy.unk0 = stamp.unk0;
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

    stream->unk8 = 0;
    stream->unkC = 0;
    stream->unk10 = 0;
    stream->command = 0;
    stream->done = 0;
    stream->buffer = NULL;
    ((s32 (*)(void *, s32, s32))*(s32 *)memsetSlot)(stream->status, 0, sizeof(stream->status));
}

/* The text for a result code. */
char *McErrorString(s32 code) {
    switch (code) {
    case 0:
        return D_00244860;
    case -1:
        return D_00244868;
    case -0x100:
        return D_00244870;
    case -0x7F:
        return D_00244888;
    case -0x7D:
        return D_00244898;
    case -0xFF:
        return D_002448A8;
    case -0xFD:
        return D_002448B8;
    case -0xFC:
        return D_002448C8;
    case -0xFB:
        return D_002448D8;
    case -0xFA:
        return D_002448E8;
    case -0xF9:
        return D_002448F8;
    case -0xF8:
        return D_00244908;
    case -0xF7:
        return D_00244918;
    case -0xF5:
        return D_00244930;
    case -0xF0:
        return D_00244940;
    default:
        return D_00244950;
    }
}

s32 *McOperationName(s32 arg0) {
    switch (arg0) {
    case 1:
        return STR_00244960;
    case 2:
        return STR_00244970;
    case 3:
        return STR_00244980;
    case 7:
        return STR_00244990;
    case 11:
        return STR_002449A0;
    case 12:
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
    case 1:
        if (value == 0) {
            stream->command = command;
            if (mcGetDiskInfo(slot, stream->status) == 0) {
                stream->done = command;
            }
            stream->value = 0;
        }
        break;
    case 2:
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
    stream->unk10 = 0;
    return 0;
}

s32 McProgressCallback(s32 slot, s32 arg1, s32 a, s32 b) {
    FieldStream *stream = &gMcWork[slot];

    stream->unk8 = b >= a ? a : b;
    stream->unkC = b;
    stream->unk10 = arg1;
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
                *out = D_002372A4 + '1';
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
