/*
 * The debug sound page, after this file's copies of the vector helpers.
 */
#include "common.h"
#include "field_msg.h"
#include "field_vec.h"
#include "field_debug.h"
#include "slots.h"

/* the main executable's pointer to its sound table and its ADX error count */
#define gDebugSdTable (**(DebugSound ***)0x104000)
#define gDebugAdxErrorCount (**(s32 **)0x104004)
#define DebugSprintf (*(void (**)(char *, const char *, ...))sprintfSlot)

typedef struct {
    u8 type; /* 0x3F: the sound type, 0x80: loaded */
    s8 attr;
    s8 bank;
    s8 sample;
    u32 key;
} DebugSound;

typedef struct {
    u8 state;
    s8 type;
    s8 count;
    s8 error;
    s32 nv;
    s32 dv;
} DebugSoundState;

typedef struct {
    s32 handle;
    s32 sound;
    s32 volume;
    s32 pan;
    s32 unk10;
} DebugSoundRequest;

typedef struct {
    s32 handle;
    s32 sound;
} DebugSoundLoad;

typedef struct {
    s8 play;
    s8 stop;
    s8 load;
} DebugSoundResult;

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
extern char *gDebugSoundTypeNames[];
extern char *gDebugSoundFlagNames[];
extern char *gDebugSoundCommandNames[];
extern s32 gDebugSoundNumber;
extern s32 gDebugSoundHandles[];
extern s32 gDebugSoundHandleIndex;
extern s32 gDebugSoundCursorLine;
extern char gDebugSoundText[];
extern DebugSoundResult gDebugSoundResults;
extern s32 gDebugSoundCommand;
extern s32 gDebugSoundNumberStep;
extern DebugSoundState gDebugSoundStatus;
extern s32 gDebugSoundCursor;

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
s32 DebugLoadFile(char *name);
void SndSetDistanceScale(f32 value);
f32 SndGetDistanceScale(void);
void SndSetDepthScale(f32 value);
f32 SndGetDepthScale(void);

#define DTypeSize DebugLightTypeSize
#define VEC_SUFFIX D
#include "field_vec_funcs.h"

static __inline__ s8 DebugSoundBank(void) {
    return gDebugSoundStatus.count;
}

/* the SOUND page: distance and depth scales, and playing sounds from the table by number */
void DebugSoundPage(void) {
    DebugSoundRequest request;
    DebugSoundLoad load;
    DebugSound *sound;
    s64 showStep;
    s32 i;

    showStep = 0;
    sound = &gDebugSdTable[gDebugSoundNumber];
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->off & PAD_TRIGGER_R) {
            if (gFieldPad->pressed & PAD_UP) {
                gDebugSoundCursor--;
            }
            if (gFieldPad->pressed & PAD_DOWN) {
                gDebugSoundCursor++;
            }
            if (gDebugSoundCursor < 0) {
                gDebugSoundCursor = 7;
            }
            if (gDebugSoundCursor >= 8) {
                gDebugSoundCursor = 0;
            }
        }
        switch (gDebugSoundCursor) {
        case 0: {
            f32 volume;
            u32 held;

            gDebugSoundCursorLine = 0;
            volume = SndGetDistanceScale();
            held = gFieldPad->held;
            if (held & PAD_LEFT) {
                volume -= 1.0f;
            }
            if (held & PAD_RIGHT) {
                volume += 1.0f;
            }
            if (volume < 1.0f) {
                volume = 1.0f;
            }
            SndSetDistanceScale(volume);
            break;
        }
        case 1: {
            f32 pitch;
            u32 held;

            gDebugSoundCursorLine = 1;
            pitch = SndGetDepthScale();
            held = gFieldPad->held;
            if (held & PAD_LEFT) {
                pitch *= 0.969697f;
            }
            if (held & PAD_RIGHT) {
                pitch *= 1.03125f;
            }
            SndSetDepthScale(pitch);
            break;
        }
        case 2:
            gDebugSoundCursorLine = 2;
            if (gFieldPad->pressed & PAD_LEFT) {
                if (--gDebugSoundHandleIndex < 0) {
                    gDebugSoundHandleIndex = 3;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                if (++gDebugSoundHandleIndex >= 4) {
                    gDebugSoundHandleIndex = 0;
                }
            }
            break;
        case 3:
            gDebugSoundCursorLine = 3;
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugSoundHandles[gDebugSoundHandleIndex]--;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugSoundHandles[gDebugSoundHandleIndex]++;
            }
            break;
        case 4:
            gDebugSoundCursorLine = 4;
            if (gFieldPad->held & PAD_TRIGGER_R) {
                u32 pressed;

                showStep = 1;
                if (gFieldPad->pressed & PAD_LEFT) {
                    gDebugSoundNumberStep *= 10;
                }
                pressed = gFieldPad->pressed;
                if (pressed & PAD_RIGHT) {
                    gDebugSoundNumberStep /= 10;
                }
                if (gDebugSoundNumberStep <= 0) {
                    gDebugSoundNumberStep = 1;
                }
                if (gDebugSoundNumberStep >= 0x3E9) {
                    gDebugSoundNumberStep = 0x3E8;
                }
                if (pressed & PAD_UP) {
                    gDebugSoundNumber += gDebugSoundNumberStep;
                }
                if (pressed & PAD_DOWN) {
                    gDebugSoundNumber -= gDebugSoundNumberStep;
                }
            } else {
                u32 pressed = gFieldPad->pressed;

                if (pressed & PAD_LEFT) {
                    gDebugSoundNumber--;
                }
                if (pressed & PAD_RIGHT) {
                    gDebugSoundNumber++;
                }
            }
            gDebugSoundNumber &= 0x1FFF;
            break;
        case 5:
            gDebugSoundCursorLine = 6;
            if (gFieldPad->pressed & PAD_LEFT) {
                if (--gDebugSoundCommand < 0) {
                    gDebugSoundCommand = 2;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                if (++gDebugSoundCommand >= 3) {
                    gDebugSoundCommand = 0;
                }
            }
            if (gFieldPad->pressed & PAD_B) {
                switch (gDebugSoundCommand) {
                case 0:
                    if ((sound->type & 0x3F) == 9) {
                        DebugLoadFile(STR_0023D360);
                    }
                    load.sound = gDebugSoundNumber;
                    load.handle = gDebugSoundHandles[gDebugSoundHandleIndex];
                    gDebugSoundResults.load = ((s32 (*)(DebugSoundLoad *))*(s32 *)sdPrepare_3Slot)(&load);
                    break;
                case 1:
                    request.sound = gDebugSoundNumber;
                    request.handle = gDebugSoundHandles[gDebugSoundHandleIndex];
                    request.volume = 0;
                    request.pan = 0;
                    request.unk10 = 0;
                    gDebugSoundResults.play = ((s32 (*)(DebugSoundRequest *))*(s32 *)sdPlaySlot)(&request);
                    break;
                case 2:
                    gDebugSoundResults.stop = (*(s32 (**)(s32))sdStopSlot)(gDebugSoundHandles[gDebugSoundHandleIndex]);
                    break;
                }
            }
            break;
        case 6:
            gDebugSoundCursorLine = 7;
            break;
        }
    }
    DebugPuts(0x20003, STR_0023D370);
    DebugPuts((gDebugSoundCursorLine + 5) | 0x10000, STR_0023D388);
    DebugPrintf(0x20005, STR_0023D390, SndGetDistanceScale());
    DebugPrintf(0x20006, STR_0023D3A8, SndGetDepthScale());
    DebugPrintf(0x1C0006, STR_0023D3C0, gDebugAdxErrorCount);
    if (showStep) {
        s32 digits = 0;
        s32 value = gDebugSoundNumberStep;

        for (i = 0; i < 4; i++) {
            value /= 10;
            if (value) {
                digits++;
            }
        }
        DebugPuts(((9 - digits) << 0x10) | 8, STR_0023D3D8);
    }
    DebugPrintf(0x20007, STR_0023D3E0, gDebugSoundHandleIndex);
    DebugPrintf(0x20008, STR_0023D3F0, gDebugSoundHandles[gDebugSoundHandleIndex]);
    DebugSprintf(gDebugSoundText, STR_0023D400, gDebugSoundNumber, gDebugSoundNumber, gDebugSoundFlagNames[sound->type >> 7]);
    DebugPuts(0x20009, gDebugSoundText);
    DebugSprintf(gDebugSoundText, STR_0023D418, gDebugSoundTypeNames[sound->type & 0x3F], sound->attr, sound->bank, sound->sample, sound->key);
    DebugPuts(0x4000A, gDebugSoundText);
    DebugPrintf(0x2000B, gDebugSoundCommandNames[gDebugSoundCommand]);
    DebugPrintf(0x2000C, STR_0023D440);
    DebugPuts((gDebugSoundHandleIndex * 3 + 0xE) | 0x10000, STR_0023D450);
    for (i = 0; i < 4; i++) {
        s32 ret = (*(s32 (**)(s32, DebugSoundState *))sdGetStatusSlot)(gDebugSoundHandles[i], &gDebugSoundStatus);

        DebugSprintf(gDebugSoundText, STR_0023D458, gDebugSoundHandles[i], gDebugSoundHandles[i], ret);
        DebugPuts((i * 3 + 0xF) | 0x20000, gDebugSoundText);
        DebugSprintf(gDebugSoundText, STR_0023D470, gDebugSoundStatus.state, gDebugSoundTypeNames[gDebugSoundStatus.type], DebugSoundBank(),
                     gDebugSoundStatus.error);
        DebugPuts((i * 3 + 0x10) | 0x40000, gDebugSoundText);
        DebugSprintf(gDebugSoundText, STR_0023D490, gDebugSoundStatus.nv, gDebugSoundStatus.dv);
        DebugPuts((i * 3 + 0x11) | 0x40000, gDebugSoundText);
    }
    if (gDebugSoundResults.play != 0) {
        DebugSprintf(gDebugSoundText, STR_0023D4A8, gDebugSoundResults.play);
        DebugPuts(0x6000B, gDebugSoundText);
    }
    if (gDebugSoundResults.stop != 0) {
        DebugSprintf(gDebugSoundText, STR_0023D4B0, gDebugSoundResults.stop);
        DebugPuts(0x10000B, gDebugSoundText);
    }
    if (gDebugSoundResults.load != 0) {
        DebugSprintf(gDebugSoundText, STR_0023D4B8, gDebugSoundResults.load);
        DebugPuts(0x1A000B, gDebugSoundText);
    }
}
