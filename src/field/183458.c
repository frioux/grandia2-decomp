#include "common.h"
#include "field_msg.h"
#include "field_debug.h"
#include "slots.h"

f32 InvSqrt(f32 x);

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisE(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

extern u8 gFieldMenuOpen;
extern u16 gMsgNotedTimer; /* frames until the noted message is closed */
extern u16 gMsgNotedId; /* that message's id */

s32 FogIsOn(void);
void FadeGet(f32 *a, f32 *b);
void MsgClose(void);
void MsgFrameUpdate(void);
void MsgFrameDraw(void);

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s8 unk4;
    s8 unk5;
    s8 unk6;
    s8 unk7;
    s8 unk8;
    s8 unk9;
    s8 unkA;
    u8 unkB;
    u8 padC[8];
    f32 x, y, z;
} Hta;

extern s32 gDebugHtaCursor;
extern s32 gDebugHtaCursorLine;
extern s32 gDebugHtaIndex;
extern char *gDebugHtaSwitchNames[];
extern s8 gDebugShowEvtAreas;
extern Hta *gDebugHtaArea;
extern s32 EvtAreaGetUse(void);
extern void EvtAreaSetUse(s32);
extern Hta *EvtAreaGet(s32);
extern void EvtAreaDebugDraw(Hta *);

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

            DebugPrintf(column | 9, STR_0023D988, gDebugHtaArea->unk2);
            DebugPrintf(column | 0xA, STR_0023D998, gDebugHtaArea->unk4);
            DebugPrintf(column | 0xB, STR_0023D9A8, gDebugHtaArea->unk5);
            DebugPrintf(column | 0xC, STR_0023D9B8, gDebugHtaArea->unk6);
            DebugPrintf(column | 0xD, STR_0023D9C8, gDebugHtaArea->unk7);
            DebugPrintf(column | 0xE, STR_0023D9D8, gDebugHtaArea->unk8);
            DebugPrintf(column | 0xF, STR_0023D9E8, gDebugHtaArea->unk9);
            DebugPrintf(column | 0x10, STR_0023D9F8, gDebugHtaArea->unkA);
            DebugPrintf(column | 0x11, STR_0023DA08, gDebugHtaArea->unkB);
            DebugPuts(column | 0x12, STR_0023DA18);
            x = gDebugHtaArea->x;
            y = gDebugHtaArea->y;
            z = gDebugHtaArea->z;
            DebugPrintf(column | 0x13, STR_0023DA20, x);
            DebugPrintf(column | 0x14, STR_0023DA30, y);
            DebugPrintf(column | 0x15, STR_0023DA40, z);
            if (i == 0) {
                EvtAreaDebugDraw(gDebugHtaArea);
            }
        }
    }
}

extern s32 gDebugMemoryAddress; /* address shown, within the low 16 MB */
extern s32 gDebugMemoryDigit;   /* digit being changed */
extern char *gDebugMemoryText;
extern char *gFieldWorkBuffer; /* drawing work memory */

const char gDebugMemoryHeads[] = STR_0023DA50;

#define LINES 24
#define LINE_SIZE 0x680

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
