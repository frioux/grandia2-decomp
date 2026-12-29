/*
 * Debug pages for hit areas and memory, after this file's copies of the
 * vector helpers.
 */
#include "common.h"
#include "field_msg.h"
#include "field_vec.h"
#include "field_debug.h"
#include "slots.h"
#include "field_evtarea.h"

#define LINES 24
#define LINE_SIZE 0x680

extern u8 gMsgWideFont;  /* wide font */
extern u8 gMsgTextColor;  /* text color */
extern u8 gMsgBoxKind;  /* kind of the open box */
extern u8 *gMsgCursor; /* command or character being read */
extern u8 gMsgSoundWait;  /* waiting for a sound to load */
extern u16 gMsgCharDelay; /* frames per character */
extern u16 gMsgLineDelay; /* frames per line */
extern f32 gMsgScriptWait; /* script wait, in frames */
extern u16 gMsgAutoCloseTimer; /* frames until the message closes itself */
extern u16 D_00236EA8;
extern u8 gTextEdgeStyle;
extern u8 gFieldMenuOpen;
extern u16 gMsgNotedTimer; /* frames until the noted message is closed */
extern u16 gMsgNotedId; /* that message's id */
extern s32 gDebugHtaCursor;
extern s32 gDebugHtaCursorLine;
extern s32 gDebugHtaIndex;
extern char *gDebugHtaSwitchNames[];
extern s8 gDebugShowEvtAreas;
extern EvtArea *gDebugHtaArea;
extern s32 gDebugMemoryAddress; /* address shown, within the low 16 MB */
extern s32 gDebugMemoryDigit;   /* digit being changed */
extern char *gDebugMemoryText;
extern char *gFieldWorkBuffer; 
void MsgStateInit(void);
void MsgReset(void);
void MsgWindowInit(void);
void MsgPortraitsInit(void);
void MsgBoxesInit(void);
s32 FogIsOn(void);
void FadeGet(s32 *color, f32 *alpha);
void MsgClose(void);
void MsgFrameUpdate(void);
void MsgFrameDraw(void);
extern s32 EvtAreaGetUse(void);
extern void EvtAreaSetUse(s32);

#define ETypeSize DebugDisplayTypeSize
#define VEC_SUFFIX E
#include "field_vec_funcs.h"

/* the HTA page: draws and lists the event areas */
void DebugHtaPage(void) {
    s32 i;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugHtaCursor -= 1;
            if (gDebugHtaCursor < 0) {
                gDebugHtaCursor = 2;
            }
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugHtaCursor += 1;
            if (gDebugHtaCursor >= 3) {
                gDebugHtaCursor = 0;
            }
        }
        switch (gDebugHtaCursor) {
        case 0:
            gDebugHtaCursorLine = 0;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gDebugShowEvtAreas == 1) {
                    gDebugShowEvtAreas = 0;
                } else {
                    gDebugShowEvtAreas = 1;
                }
            }
            break;
        case 1:
            gDebugHtaCursorLine = gDebugHtaCursor;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (EvtAreaGetUse() != 0) {
                    EvtAreaSetUse(0);
                } else {
                    EvtAreaSetUse(1);
                }
            }
            break;
        case 2:
            gDebugHtaCursorLine = gDebugHtaCursor;
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugHtaIndex -= 1;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugHtaIndex += 1;
            }
            if (gDebugHtaIndex < 0) {
                gDebugHtaIndex = 0;
            }
            break;
        }
    }
    DebugPuts((gDebugHtaCursorLine + 5) | 0x10000, STR_0023D958);
    DebugPrintf(0x20005, STR_0023D960, gDebugHtaSwitchNames[gDebugShowEvtAreas]);
    DebugPrintf(0x20006, STR_0023D970, gDebugHtaSwitchNames[EvtAreaGetUse()]);
    DebugPrintf(0x20007, STR_0023D980, gDebugHtaIndex);
    for (i = 0; i < 3; i++) {
        gDebugHtaArea = EvtAreaGet(gDebugHtaIndex + i);
        if (gDebugHtaArea != 0) {
            s32 column = (i * 13 + 2) << 16;
            f32 x, y, z;

            DebugPrintf(column | 9, STR_0023D988, gDebugHtaArea->id);
            DebugPrintf(column | 0xA, STR_0023D998, gDebugHtaArea->state);
            DebugPrintf(column | 0xB, STR_0023D9A8, gDebugHtaArea->target);
            DebugPrintf(column | 0xC, STR_0023D9B8, gDebugHtaArea->shape);
            DebugPrintf(column | 0xD, STR_0023D9C8, (s8)gDebugHtaArea->flags);
            DebugPrintf(column | 0xE, STR_0023D9D8, gDebugHtaArea->mode);
            DebugPrintf(column | 0xF, STR_0023D9E8, (s8)gDebugHtaArea->chk);
            DebugPrintf(column | 0x10, STR_0023D9F8, gDebugHtaArea->unkA);
            DebugPrintf(column | 0x11, STR_0023DA08, (u8)gDebugHtaArea->result);
            DebugPuts(column | 0x12, STR_0023DA18);
            x = gDebugHtaArea->pos[0];
            y = gDebugHtaArea->pos[1];
            z = gDebugHtaArea->pos[2];
            DebugPrintf(column | 0x13, STR_0023DA20, x);
            DebugPrintf(column | 0x14, STR_0023DA30, y);
            DebugPrintf(column | 0x15, STR_0023DA40, z);
            if (i == 0) {
                EvtAreaDebugDraw(gDebugHtaArea);
            }
        }
    }
}

/* drawing work memory */
const char gDebugMemoryHeads[] = STR_0023DA50;

/* "MEMORY": a hex and character dump, 24 lines of 8 bytes. The address is the
 * Dreamcast's main RAM. */
void DebugMemoryPage(void) {
    u8 *p;
    s32 i;
    s32 step;
    char *s;
    s32 address;

    gDebugMemoryText = gFieldWorkBuffer;
    DebugPuts(0xA0002, STR_0023DA70);
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_LEFT) {
            gDebugMemoryDigit -= 1;
        }
        if (gFieldPad->pressed & PAD_RIGHT) {
            gDebugMemoryDigit += 1;
        }
        if (gDebugMemoryDigit >= 5) {
            gDebugMemoryDigit = 0;
        }
        if (gDebugMemoryDigit < 0) {
            gDebugMemoryDigit = 4;
        }
        step = 0;
        if (gFieldPad->pressed & PAD_UP) {
            step = 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            step = -1;
        }
        gDebugMemoryAddress += (0x10 << ((4 - gDebugMemoryDigit) * 4)) * step;
    }
    gDebugMemoryAddress &= 0xFFFFFF;
    p = (u8 *)(gDebugMemoryAddress | 0x8C000000);
    for (i = 0; i < LINES; i++) {
        s32 j;

        s = gDebugMemoryText + i * LINE_SIZE;
        for (j = 0; j < 8; j++) {
            s8 byte = p[j];
            s32 digit = byte >> 4 & 0xF;

            *s++ = ' ';
            if (digit >= 10) {
                *s = digit + 'A' - 10;
            } else {
                *s = digit + '0';
            }
            s++;
            digit = byte & 0xF;
            if (digit >= 10) {
                *s = digit + 'A' - 10;
            } else {
                *s = digit + '0';
            }
            s++;
        }
        *s++ = ' ';
        for (j = 0; j < 8; j++) {
            *s++ = *p++;
        }
        *s = 0;
    }
    DebugPuts(((gDebugMemoryDigit + 0xB) << 16) | 3, STR_0023DA78);
    DebugPrintf(0x20004, STR_0023DA80, gDebugMemoryAddress);
    DebugPuts(0x10006, gDebugMemoryHeads);
    for (i = 0; i < LINES; i++) {
        address = gDebugMemoryAddress;
        s = gDebugMemoryText;
        DebugPrintf((i + 7) | 0x10000, STR_0023DA90, address + i * 8, s + i * LINE_SIZE);
    }
}
