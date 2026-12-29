/*
 * The debug motion page, after this file's copies of the vector helpers.
 */
#include "common.h"
#include "field_msg.h"
#include "field_vec.h"
#include "field_debug.h"
#include "slots.h"

typedef struct {
    u8 pad0[2];
    s16 index;
    s16 id;
    u8 pad6[2];
    s16 frame;
    u8 padA[0xA];
    f32 position[3];
    u8 pad20[0x30];
    f32 rotation[3];
} Motion;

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
extern char *gDebugMotionShowNames[];
extern s32 gDebugMotionShow; /* shown or not */
extern s32 gDebugMotionCursor; /* row */
extern s32 gDebugMotionFirst; /* first listed */
extern s32 gDebugMotionCursorLine; /* cursor line */
extern s32 D_2465F0[];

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
extern Motion *SndGetEmitter(s32);
extern s32 SndGetEmitterCount(void);

#define FTypeSize DebugMessageTypeSize
#define VEC_SUFFIX F
#include "field_vec_funcs.h"

static __inline__ s32 Listed(s32 index, s32 count) {
    return index < count;
}

/* "MOTION": lists the motions that are playing, four at a time */
void DebugMotionPage(void) {
    Motion *motion;
    s32 count;
    s32 i;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugMotionCursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugMotionCursor -= 1;
        }
        if (gDebugMotionCursor >= 3) {
            gDebugMotionCursor = 0;
        }
        if (gDebugMotionCursor < 0) {
            gDebugMotionCursor = 2;
        }
        switch (gDebugMotionCursor) {
        case 0:
            gDebugMotionCursorLine = 0;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gDebugMotionShow != 0) {
                    gDebugMotionShow = 0;
                } else {
                    gDebugMotionShow = 1;
                }
            }
            break;
        case 1:
            gDebugMotionCursorLine = gDebugMotionCursor;
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugMotionFirst += 1;
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugMotionFirst -= 1;
                if (gDebugMotionFirst < 0) {
                    gDebugMotionFirst = 0;
                }
            }
            break;
        case 2:
            gDebugMotionCursorLine = gDebugMotionCursor;
            break;
        }
    }
    count = SndGetEmitterCount();
    DebugPuts(0x20003, STR_0023DDF8);
    DebugPrintf(0xF0003, STR_0023DE08, count);
    DebugPuts((gDebugMotionCursorLine + 4) | 0x10000, STR_0023DE18);
    DebugPuts(0x20004, STR_0023DE20);
    DebugPuts(0xC0004, gDebugMotionShowNames[gDebugMotionShow]);
    DebugPuts(0x20005, STR_0023DE30);
    for (i = 0; i < 4 && Listed(gDebugMotionFirst + i, count); i++) {
        s32 line = i * 5 + 7;

        motion = SndGetEmitter(gDebugMotionFirst + i);
        if (motion != NULL) {
            (*(void (**)(s16, s32 *))sdGetStatusSlot)(motion->id, D_2465F0);
            DebugPrintf(line | 0x20000, STR_0023DE40, gDebugMotionFirst + i);
            DebugPrintf(line | 0xA0000, STR_0023DE50, motion->frame);
            DebugPrintf(line | 0x140000, STR_0023DE60, motion->index);
            DebugPrintf(line | 0x220000, STR_0023DE70, motion->id);
            DebugPrintf((line + 1) | 0x20000, STR_0023DE80, motion->position[0], motion->position[1],
                        motion->position[2]);
            DebugPrintf((line + 2) | 0x20000, STR_0023DEA0, motion->rotation[0], motion->rotation[1],
                        motion->rotation[2]);
            DebugPrintf((line + 3) | 0x20000, STR_0023DEC0, D_2465F0[1]);
        }
    }
}
