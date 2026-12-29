#include "common.h"
#include "field_msg.h"
#include "slots.h"

extern u8 *gMsgCursor; /* command or character being read */

/* Reads a character of one or two bytes; returns how many. */
s32 MsgReadChar(u16 *out) {
    s32 length = 1;
    u8 *p = gMsgCursor;
    u16 c = *p++;

    *out = c;
    if (c >= 0x20 && *p >= 0xF0) {
        *out = c | (*p++ << 8);
        length = 2;
    }
    gMsgCursor = p;
    return length;
}

/*
 * The page-text control codes (below 0x20) that MsgLayout meets
 * (docs/voice-hooks.md, "Page codes"). gMsgCursor is the byte after the code.
 */

/* What the font functions take. */
typedef struct {
    u8 *surface;
    s32 layer;
    s32 unk8[5];
    u16 *text;
} DigitDraw;

/* A transition of four values (code 0x0D). */
typedef struct {
    s32 mode;
    s32 frames;
    f32 start;
    f32 to[4];
    f32 now;
    f32 value[4];
} MsgFade;

typedef struct {
    u8 pad0[0x16];
    u16 flags;
} ActorAnim;

typedef struct {
    u8 pad0[7];
    s8 unk7;
    u8 pad8[10];
} PortraitRecord;

extern u8 gMsgTextColor;    /* text color */
extern u8 gMsgBoxKind;    /* kind of the open box */
extern u16 gMsgActorBank;   /* animation bank */
extern u8 *gMsgCursor;   /* the byte being read */
extern s32 gTextWork;
extern s32 gTextSideBitmap;
extern u8 gMsgFastForward;    /* fast-forwarding */
extern u8 gMsgSoundWait;    /* waiting for a sound to load */
extern u16 gMsgSoundWaitHandle;   /* channel waited on */
extern u16 gMsgCharDelay;   /* text speed, frames a step */
extern u16 gTextFlags;
extern u8 gTextTexList[];
extern MsgFade gMsgTransition;
extern PortraitRecord gMenuTutorialArrows[];

u8 *EvtScnrReadU16(u8 *p, u16 *value);
u8 *EvtScnrReadU32(u8 *p, s32 *value);
u8 *EvtScnrOpFlag(u8 *p);
s32 ScriptVarRead(s32 width, s32 var);
void SaveWordToVar(void);
void MsgPlayChannelSound(u8 channel, s16 sound, u8 volume);
void MsgPortraitSet(u8 face, u8 side);
void MsgPageBreak(void);
void MsgNewLine(void);
void MsgCodeWinNotice(void);
void MsgNextSpeaker();
void MsgArrowShow(u16 kind, u16 where);
void SaveWordAdd(s32 value);
void SaveWordSub(s32 value);
void MsgBoxTextClear(void);
void MsgChoiceBegin(void);
u8 *MsgEventBoxBegin(u8 *p);
void MsgPageEnd(void);
void SndSetBankVolume(u8, u8, u8);
void SndSetLoop(u8, u8);
void TextDrawAtCursor(DigitDraw *draw);
void TextFill(s32, s32, s32);
s32 FldIntToDigits(s32 value, u8 *digits, s32 size);
ActorAnim *OccFindById(s32 actor);
void OccWakeById(s16 actor);
s8 *OccsFindById(s32 actor);
void OccsWakeById(s16 actor);

/* `next` is what MsgReadChar read ahead; it is not used. */
void MsgPageCode(u8 code, u16 next) {
    u8 arg[4];
    u16 value[8];
    s32 number[4];
    u8 digits[16];
    DigitDraw draw;
    SdStatus status;
    u8 unused[0x120]; /* frame space nothing here touches */
    u16 digit[8];
    MsgFade *fade = &gMsgTransition;
    u8 *p = gMsgCursor;

    switch (code) {
    /* end of the message: close once dismissed */
    case 0x00:
    case 0x01:
    case 0x02:
        MsgPageEnd();
        gWin.flags |= WIN_CLOSING;
        break;

    /* animation bank */
    case 0x04:
        gMsgActorBank = *p++ << 8;
        break;

    /* actor animation; kinds 2 and 3 try again until it finishes */
    case 0x05:
        arg[0] = *p++;
        arg[1] = *p++;
        switch (arg[0]) {
        case 0:
            OccWakeById(gMsgActorBank + arg[1]);
            gWin.flags |= WIN_LAYOUT | WIN_PAUSE;
            break;
        case 1:
            OccsWakeById(gMsgActorBank + arg[1]);
            gWin.flags |= WIN_LAYOUT | WIN_PAUSE;
            break;
        case 2: {
            ActorAnim *anim = OccFindById(gMsgActorBank + arg[1]);

            if (anim != NULL && (anim->flags & 0x10)) {
                p -= 3;
                gMsgCursor = p;
                gWin.flags |= WIN_LAYOUT | WIN_PAUSE;
                return;
            }
            break;
        }
        case 3: {
            s8 *busy = OccsFindById(gMsgActorBank + arg[1]);

            if (busy != NULL && *busy) {
                p -= 3;
                gMsgCursor = p;
                gWin.flags |= WIN_LAYOUT | WIN_PAUSE;
                return;
            }
            break;
        }
        }
        break;

    /* game flag */
    case 0x0B:
        p = EvtScnrOpFlag(p);
        break;

    case 0x0D: {
        f32 t;

        arg[0] = *p++;
        fade->now = (fade->now - fade->start) * ((f32)fade->frames * 0.0625f) + fade->start;
        t = (njCos(fade->frames << 11) + 1.0f) * 0.5f;
        fade->value[0] = (fade->to[0] - fade->value[0]) * t + fade->value[0];
        fade->value[1] = (fade->to[1] - fade->value[1]) * t + fade->value[1];
        fade->value[2] = (fade->to[2] - fade->value[2]) * t + fade->value[2];
        fade->value[3] = (fade->to[3] - fade->value[3]) * t + fade->value[3];
        if (arg[0] == 0) {
            p = EvtScnrReadU16(EvtScnrReadU16(EvtScnrReadU16(EvtScnrReadU16(p, &value[0]), &value[1]), &value[2]), &value[3]);
            fade->mode = 2;
            fade->frames = 0x10;
            fade->start = 1.0f;
            fade->to[0] = value[0];
            fade->to[1] = value[1];
            fade->to[2] = value[2];
            fade->to[3] = value[3];
        } else if (arg[0] == 1) {
            fade->mode = 1;
            fade->frames = 0x10;
            fade->start = 0.0f;
            fade->to[2] = 600.0f;
            fade->to[3] = 600.0f;
        }
        break;
    }

    /* save data operations; kind 3 draws variable 0x120 in digits */
    case 0x13:
        arg[0] = *gMsgCursor++;
        if (arg[0] != 3) {
            gMsgCursor = EvtScnrReadU32(gMsgCursor, number);
        }
        switch (arg[0]) {
        case 0:
            SaveWordToVar();
            break;
        case 1:
            SaveWordAdd(number[0]);
            break;
        case 2:
            SaveWordSub(number[0]);
            break;
        case 3: {
            s32 i;

            number[0] = ScriptVarRead(2, 0x120);
            FldIntToDigits(number[0], digits, 7);
            draw.surface = gTextTexList;
            for (i = 0; digits[i] != 0; i++) {
                if (gBoxes[0].kind != 0xFF) {
                    draw.layer = 0;
                    digit[0] = digits[i] + 0x30;
                    draw.text = digit;
                    TextDrawAtCursor(&draw);
                } else if (gBoxes[1].kind != 0xFF) {
                    draw.layer = 1;
                    digit[0] = digits[i] + 0x30;
                    draw.text = digit;
                    TextDrawAtCursor(&draw);
                }
                gWin.x += 0x18;
            }
            break;
        }
        }
        break;

    /* sound: channel, operation, sound, volume */
    case 0x14:
        arg[0] = *p++;
        arg[1] = *p++;
        p = EvtScnrReadU16(p, &value[0]);
        arg[2] = *p++;
        switch (arg[1]) {
        case 0:
            MsgPlayChannelSound(arg[0], value[0], arg[2]);
            break;
        case 1:
            gChannels[arg[0]].handle = ((s32 (*)(u16))SndAlloc)(value[0]);
            gMsgSoundWait = 1;
            gMsgSoundWaitHandle = gChannels[arg[0]].handle;
            return;
        case 2:
            sdGetStatus(gChannels[arg[0]].handle, &status);
            if (status.state == SD_LOADING) {
                gMsgSoundWait = 1;
                gMsgCursor -= 6;
                gMsgSoundWaitHandle = gChannels[arg[0]].handle;
                return;
            }
            if (gChannels[arg[0]].sound != value[0]) {
                if (status.state == SD_READY) {
                    gChannels[arg[0]].sound = value[0];
                    ((s32 (*)(s32, u16))SndPlay)(gChannels[arg[0]].handle, value[0]);
                    SndSetVolume(gChannels[arg[0]].handle, arg[2], 0);
                }
            } else if (gMsg.id == 0x1000) {
                SndSetVolume(gChannels[arg[0]].handle, arg[2], 0xF5);
            } else {
                SndSetVolume(gChannels[arg[0]].handle, arg[2], 0);
            }
            gMsgSoundWait = 0;
            break;
        case 3:
            if (gChannels[arg[0]].handle != -1) {
                ((s32 (*)(s32))SndFree)(gChannels[arg[0]].handle);
                gChannels[arg[0]].handle = -1;
                gChannels[arg[0]].sound = -1;
            }
            break;
        case 4:
            gMsgSoundWait = 1;
            gMsgSoundWaitHandle = gChannels[arg[0]].handle;
            return;
        }
        break;

    /* volume and fades */
    case 0x15:
        arg[0] = *p++;
        arg[1] = *p++;
        arg[2] = *p++;
        arg[3] = *p++;
        switch (arg[0]) {
        case 0:
            SndSetVolume(gChannels[arg[1]].handle, arg[2], arg[3]);
            break;
        case 1:
            SndSetBankVolume(arg[1], arg[2], arg[3]);
            break;
        case 2:
            SndSetLoop(arg[1], arg[2] & 1);
            break;
        }
        break;

    case 0x16:
        arg[0] = *p++;
        switch (arg[0]) {
        case 0x11:
            arg[1] = *p++;
            if (arg[1] < 8) {
                (arg[1] + gMenuTutorialArrows)->unk7 = 0;
            }
            break;
        case 0x12:
            arg[1] = *p++;
            if (arg[1] < 8) {
                (arg[1] + gMenuTutorialArrows)->unk7 = -1;
            }
            break;
        }
        break;

    /* next box: completes the page before it */
    case 0x17:
        arg[0] = *p++;
        if (gTextFlags & 1) {
            if (!(gWin.flags & WIN_CHOICE)) {
                gWin.x = 0;
                gWin.line += 2;
                MsgBoxTextClear();
            }
        }
        if (arg[0] != 0x20 && arg[0] != 0) {
            TextFill(gTextWork, 0, 0x20000);
            TextFill(gTextSideBitmap, 0, 0x2000);
        }
        if (arg[0] == 0) {
            MsgPageEnd();
        } else if (arg[0] == 0x20) {
            p = MsgEventBoxBegin(p);
        } else if (arg[0] == 0x40) {
            MsgChoiceBegin();
        } else if (arg[0] == 0x80) {
            MsgCodeWinNotice();
        } else if (gMsgBoxKind != 0xFF) {
            MsgNextSpeaker(arg[0]);
        }
        gMsgBoxKind = arg[0];
        break;

    /* portrait: side, face */
    case 0x18:
        arg[0] = *p++;
        arg[1] = *p++;
        MsgPortraitSet(arg[1], arg[0]);
        break;

    case 0x1A:
        MsgPageBreak();
        break;

    /* page complete, dismissed without a button */
    case 0x1B:
        gWin.flags |= 0x8000 | WIN_PAGE_DONE | WIN_PAUSE;
        if (gMsgBoxKind == 2) {
            MsgArrowShow(1, 0);
        } else {
            MsgArrowShow(1, 1);
        }
        break;

    /* text speed */
    case 0x1C:
        arg[0] = *p++;
        if (arg[0] == 0) {
            gMsgCharDelay = 0;
            gMsgFastForward |= 3;
            gWin.flags = (gWin.flags & ~WIN_TIMER) | WIN_LAYOUT;
        } else {
            if (gMsgFastForward == 3) {
                gMsgFastForward = 0;
            }
            if (gMsgFastForward != 0) {
                break;
            }
            if (arg[0] == 0xFF) {
                gMsgCharDelay = 1;
            } else {
                gMsgCharDelay = arg[0];
            }
        }
        break;

    /* pause for frames, or until a channel's stream reaches a position */
    case 0x1D:
        arg[0] = *p++;
        if (arg[0] == 0xFF) {
            arg[1] = *p++;
            if (gMsgFastForward == 3) {
                gMsgFastForward = 0;
            }
            if (gMsgFastForward == 0) {
                gWin.flags |= WIN_TIMER | WIN_PAUSE;
                gWin.timer = arg[1];
            }
        } else if (gChannels[arg[0]].handle != -1) {
            SdStatus stream;

            p = EvtScnrReadU16(p, &value[0]);
            sdGetStatus(gChannels[arg[0]].handle, &stream);
            if (EvtScnrFlagGet(0x8CA)) {
                if (!((f32)(stream.position * 1.2) < value[0])) {
                    break;
                }
            } else if (!(stream.position < value[0])) {
                break;
            }
            if (stream.state != 0) {
                p -= 4;
                gMsgCursor = p;
                gWin.flags |= WIN_TIMER | WIN_PAUSE;
                return;
            }
        }
        break;

    /* text color */
    case 0x1E:
        arg[0] = *p++;
        gMsgTextColor = arg[0];
        break;

    case 0x1F:
        MsgNewLine();
        break;
    }
    gMsgCursor = p;
}
