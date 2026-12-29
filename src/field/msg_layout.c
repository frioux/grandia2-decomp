/*
 * Laying out a message: opening its window, reading characters and the codes
 * among them, pages and choices.
 */
#include "common.h"
#include "field_msg.h"
#include "field_text.h"
#include "slots.h"

/*
 * The page-text control codes (below 0x20) that MsgLayout meets
 * (docs/voice-hooks.md, "Page codes"). gMsgCursor is the byte after the code.
 */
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
    s8 state; /* 0: shown, -1: hidden */
    u8 pad8[10];
} TutorialArrow;

typedef struct {
    u8 pad0[0x22];
    u8 shownFlags; /* every page end sets the low seven */
} SavedMsgState;

extern u8 gMsgBoxKind; /* kind of the open box */
extern u8 gMsgForcedBox; /* box kind the request asked for */
extern s16 gMsgAutoCloseTimer;
extern u8 gMsgTextColor; /* text color */
extern u8 *gMsgCursor;   /* the byte being read */
extern u8 gMsgTextPage;
extern u8 gMsgFastForward;
extern u16 gMsgCharDelay;   /* text speed, frames a step */
extern u16 gTextFlags;
extern u8 gTextTexList[];
extern u16 gMsgActorBank;   /* animation bank */
extern s32 gTextWork;
extern s32 gTextSideBitmap;
extern u8 gMsgSoundWait;    /* waiting for a sound to load */
extern u16 gMsgSoundWaitHandle;   /* channel waited on */
extern MsgFade gMsgTransition;
extern TutorialArrow gMenuTutorialArrows[];
extern u16 gMsgLineDelay; /* frames per line */
extern u8 gMsgBoxSetupKind[];
extern SavedMsgState *gSaveData;
extern u16 gMsgArrowPendingShow; /* arrow to show when the timer ends */
extern u16 gMsgArrowPendingPlace;

void MsgBoxTextClear();
u8 *TextDrawBoxLine(TextRender *draw);
u8 *TextDrawPage(TextRender *draw, s32 small);
u8 *EvtScnrReadU16(u8 *p, u16 *value);
u8 *EvtScnrReadU32(u8 *p, s32 *value);
u8 *EvtScnrOpFlag(u8 *p);
s32 ScriptVarRead(s32 width, s32 var); /* the definition has a third argument, ignored on a read */
void SaveGoldToVar(void);
void MsgPlayChannelSound(u8 channel, s16 sound, u8 volume);
void MsgPortraitSet(u8 face, u8 side);
void SaveGoldAdd(s32 value);
void SaveGoldSub(s32 value);
void SndSetBankVolume(u8, u8, u8);
void SndSetLoop(u8, u8);
void TextDrawAtCursor(TextRender *draw);
void TextFill(void *dst, u16 value, s32 size);
s32 FldIntToDigits(s32 value, u8 *digits, s32 size);
ActorAnim *OccFindById(s32 actor);
void OccWakeById(s16 actor);
s8 *OccsFindById(s32 actor);
void OccsWakeById(s16 actor);
void MsgBoxSetup(s32 type, u8 *left, u8 *top, u8 *right, u8 *bottom, u8 mode, u16 value, u8 *vars);
void MsgCursorSet(u8 kind, u16 x, u16 y);
void TextClear(s32 arg);
void TextBoxClear(TextRender *render);

/* MsgReadChar only uses the first; the call here passes both. */
s32 MsgReadChar();
void MsgPageCode(u8 code, u16 next);
void MsgPageBreak(void);
void MsgNewLine(void);
void MsgCodeWinNotice(void);
void MsgNextSpeaker();
void MsgArrowShow(u16 kind, u16 where);
void MsgChoiceBegin(void);
u8 *MsgEventBoxBegin(u8 *p);
void MsgPageEnd(void);
void MsgEventBoxDraw(u16 left, u16 top, u16 right, u16 bottom);
void MsgTextClear(s32 which);

void MsgHighlightClear(void) {
    if (gWin.state != WIN_CLOSED && (gWin.flags & WIN_HIGHLIGHT)) {
        gWin.flags &= ~WIN_HIGHLIGHT;
    }
}

/* Opens the text window over the given cells; 1 if it is already open. */
s32 MsgWindowOpen(u8 left, u8 top, u8 right, u8 bottom, u8 *text) {
    s32 result;

    gWin.timer = 0;
    result = 1;
    if (gWin.state == WIN_CLOSED) {
    gWin.state = 1;
    if (gMsgBoxKind == 1 || gMsgBoxKind == 2) {
        gWin.flags = WIN_LAYOUT;
    } else if (gMsgBoxKind == 0x80) {
        if (gMsgAutoCloseTimer != 0) {
            gWin.flags = 0x1001;
        } else {
            gWin.flags = 0x3001;
        }
    }
    gWin.rect[0] = left;
    gWin.rect[1] = top;
    gWin.rect[2] = right;
    gWin.rect[3] = bottom;
    gWin.x = 0;
    gWin.line = 0;
    gWin.timer = 0;
    gWin.choice = 0;
    if (gMsgForcedBox >= 5) {
        gWin.text = text + 2;
    } else {
        gWin.text = text;
    }
        result = 0;
    }
    return result;

}

/* Highlights the line being laid out if it is the selected choice. */
void MsgChoiceColor(void) {
    if (gWin.line >> 1 == gWin.choice) {
        gMsgTextColor = 0xEF;
    } else {
        gMsgTextColor = 0xF;
    }
}

/*
 * Lays out page text from gMsgCursor until the step is over: one character
 * and then the text timer, or all of it when fast-forwarding and in choice and
 * event boxes. Codes below 0x20 go to MsgPageCode.
 */
void MsgLayout(void) {
    TextRender draw;
    u16 c;
    u16 next;
    s32 layer;
    s32 length;
    u16 *pc = &c;
    u16 *pn = &next;

    gWin.prevX = gWin.x;
    gWin.prevLine = gWin.line;
    gWin.hasHighlight = 0;
    layer = 2;
    if (gMsgBoxKind == 1) {
        layer = 0;
    }
    layer += gMsgTextPage;
    do {
        length = MsgReadChar(pc, pn);
        if (c < 0x20) {
            if (c != 0x17 && c != 0x1F && c != 0x1A) {
                if (gTextFlags & 1) {
                    MsgBoxTextClear();
                }
            }
            MsgPageCode(c, next);
            gTextFlags &= ~1;
        } else {
            u8 color = gMsgTextColor;

            gTextFlags |= 1;
            draw.texture = gTextTexList;
            draw.page = layer;
            if (gMsgFastForward || (gWin.flags & 0x3000)) {
                gMsgCursor -= length;
                draw.text = gMsgCursor;
                gMsgCursor = TextDrawPage(&draw, 0);
            } else if ((gWin.flags & WIN_CHOICE) || (gWin.flags & WIN_EVENT)) {
                if (gWin.flags & WIN_EVENT) {
                    if (gMsgTextPage) {
                        draw.page = 2;
                    } else {
                        draw.page = 3;
                    }
                }
                gWin.flags &= ~WIN_PAGE_DONE;
                gMsgCursor -= length;
                draw.text = gMsgCursor;
                gMsgCursor = TextDrawPage(&draw, 1);
            } else {
                gMsgCursor -= length;
                draw.text = gMsgCursor;
                gMsgCursor = TextDrawBoxLine(&draw);
            }
            gMsgTextColor = color;
            if (!gMsgFastForward && !(gWin.flags & 0x3060)) {
                if (!(gWin.flags & WIN_TIMER)) {
                    gWin.flags |= WIN_TIMER;
                    gWin.timer = gMsgCharDelay;
                    break;
                }
            }
        }
        if (gWin.flags & WIN_PAUSE) {
            gWin.flags &= ~WIN_PAUSE;
            break;
        }
    } while (!(gWin.flags & WIN_CLOSING));
    if (gWin.hasHighlight) {
        gWin.flags |= WIN_HIGHLIGHT;
    }
    if (c != 5 && !(gWin.flags & WIN_EVENT)) {
        gMsgTextPage ^= 1;
    }
}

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

/* `next` is what MsgReadChar read ahead; it is not used. */
void MsgPageCode(u8 code, u16 next) {
    u8 arg[4];
    u16 value[8];
    s32 number[4];
    u8 digits[16];
    TextRender draw;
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
            SaveGoldToVar();
            break;
        case 1:
            SaveGoldAdd(number[0]);
            break;
        case 2:
            SaveGoldSub(number[0]);
            break;
        case 3: {
            s32 i;

            number[0] = ScriptVarRead(2, 0x120);
            FldIntToDigits(number[0], digits, 7);
            draw.texture = gTextTexList;
            for (i = 0; digits[i] != 0; i++) {
                if (gBoxes[0].kind != 0xFF) {
                    draw.page = 0;
                    digit[0] = digits[i] + 0x30;
                    draw.text = digit;
                    TextDrawAtCursor(&draw);
                } else if (gBoxes[1].kind != 0xFF) {
                    draw.page = 1;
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
                (arg[1] + gMenuTutorialArrows)->state = 0;
            }
            break;
        case 0x12:
            arg[1] = *p++;
            if (arg[1] < 8) {
                (arg[1] + gMenuTutorialArrows)->state = -1;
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

/* Page code 0x1F. */
void MsgNewLine(void) {
    gWin.x = 0;
    gWin.line += 2;
    if (gTextFlags & 1) {
        MsgBoxTextClear();
    }
    if (gMsgFastForward == 0 && !(gWin.flags & (WIN_CHOICE | WIN_EVENT | 0x1000))) {
        gWin.flags |= WIN_TIMER | WIN_PAUSE;
        gWin.timer = gMsgLineDelay;
    }
}

/* Page code 0x1A: the page is complete. */
void MsgPageBreak(void) {
    gWin.x = 0;
    gWin.flags |= WIN_PAGE_DONE | WIN_PAUSE;
    gWin.line += 2;
    if (gTextFlags & 1) {
        MsgBoxTextClear();
    }
    gWin.line = 0;
    if (!(gWin.flags & 0x2000)) {
        if (gMsgBoxKind == 2) {
            MsgArrowShow(1, 0);
        } else {
            MsgArrowShow(1, 1);
        }
    }
    gMsgFastForward = 0;
}

void MsgChoiceBegin(void) {
    u8 rect[4];
    u8 low, high;

    if (gMsgBoxKind != 2) {
        if (gWin.hasHighlight == 0) {
            gWin.x = 0;
            gWin.choice = 0;
            gWin.line = 0;
            low = gMsgCursor[0];
            gMsgCursor++;
            high = gMsgCursor[0];
            gMsgCursor++;
            gWin.choiceCount = high >> 5;
            MsgBoxSetup(2, &rect[0], &rect[1], &rect[2], &rect[3], high >> 5, low | ((high & 0x1F) << 8), gMsgBoxSetupKind);
            gWin.rect[0] = rect[0];
            gWin.rect[1] = rect[1];
            gWin.flags |= WIN_CHOICE | WIN_LAYOUT;
            gWin.choiceText = gMsgCursor + 2;
        } else {
            gWin.flags |= WIN_PAUSE | WIN_LAYOUT;
            gMsgCursor--;
        }
        MsgCursorSet(0, 0, 0);
    }
}

u8 *MsgEventBoxBegin(u8 *script) {
    u8 rect[4];
    u8 low, high;

    if (gMsgBoxKind != 2) {
        if (gWin.flags & WIN_EVENT_PAGE) {
            gWin.x = 0;
            gWin.line = 0;
            low = *script++;
            high = *script++;
            MsgBoxSetup(3, &rect[0], &rect[1], &rect[2], &rect[3], high >> 5, low | ((high & 0x1F) << 8), gMsgBoxSetupKind);
            MsgEventBoxDraw(rect[0], rect[1], rect[2], rect[3]);
            TextClear(2);
            gWin.rect[0] = rect[0];
            gWin.flags = (gWin.flags & ~WIN_EVENT_PAGE) | WIN_EVENT;
            gWin.rect[1] = rect[1];
            gWin.choiceText = script;
        } else {
            gWin.flags |= WIN_EVENT_PAGE | WIN_PAGE_DONE | WIN_PAUSE;
            script -= 2;
        }
        if (!(gWin.flags & WIN_AUTO)) {
            MsgArrowShow(1, 1);
        }
    }
    return script;
}

/* Sets up box kind 0x80. */
void MsgCodeWinNotice(void) {
    if (gMsgBoxKind != 2) {
        gWin.flags |= 0x2000;
        if (gMsg.id == 0xEF00) {
            gMsgForcedBox = 6;
        } else {
            gMsgForcedBox = 5;
        }
        MsgCursorSet(0, 0, 0);
    }
}

/* finishes a page: waits for the player, with the arrow where the box wants it */
void MsgPageEnd(void) {
    gSaveData->shownFlags |= 0x7F;
    gWin.flags |= WIN_PAGE_DONE | WIN_CLOSING;
    if (gWin.flags & WIN_CHOICE) {
        MsgTextClear(0xFF);
        return;
    }
    if (!(*(u32 *)&gWin & 0x30000000)) { /* flags 0x1000 and 0x2000, read as a word */
        if (gMsgBoxKind == 2) {
            gWin.rect[1] = 0x13;
            MsgArrowShow(1, 0);
        } else {
            gWin.rect[1] = 1;
            MsgArrowShow(1, 1);
        }
    }
    if (EvtScnrFlagGet(0x8F2) != 0) {
        MsgTextClear(0xFF);
    }
    gMsgFastForward = 0;
}

/* Code 0x17 inside a box: completes the page before the next speaker's. */
void MsgNextSpeaker(void) {
    gWin.x = 0;
    gWin.line = 0;
    gWin.flags |= WIN_WIDE_PAGE | WIN_PAGE_DONE | WIN_PAUSE;
    if (!(gWin.flags & WIN_AUTO)) {
        if (gMsgBoxKind == 2) {
            gWin.rect[1] = 0x13;
            MsgArrowShow(1, 0);
            NO_TAIL_CALL();
        } else {
            gWin.rect[1] = 1;
            MsgArrowShow(1, 1);
            NO_TAIL_CALL();
        }
    }
}

/* Shows the arrow that asks for a button, below or above the text. */
void MsgArrowShow(u16 kind, u16 where) {
    if (!(gWin.flags & WIN_NO_ARROW)) {
        if (gWin.timer != 0) {
            gMsgArrowPendingShow = kind;
            gMsgArrowPendingPlace = where;
        } else if (where == 0) {
            MsgCursorSet(kind, 0x230, 0x88);
            NO_TAIL_CALL();
        } else if (where == 1) {
            MsgCursorSet(kind, 0x230, 0x1A8);
            NO_TAIL_CALL();
        }
    }
}

/* clears the text of box `which` (0xFF, or in the tutorial: all of it) */
void MsgTextClear(s32 which) {
    s32 box = which & 0xFF;

    if (box == 0xFF) {
        TextClear(0);
        return;
    }
    if (EvtScnrFlagGet(0x8DF) != 0) {
        TextClear(0);
        return;
    }
    TextClear(box);
}

/* clears the lines of an event box and shows its arrow */
void MsgEventBoxDraw(u16 left, u16 top, u16 right, u16 bottom) {
    TextRender render;
    s32 pixels;

    render.texture = gTextTexList;
    if (gMsgTextPage == 1) {
        render.page = 0;
    } else {
        render.page = 1;
    }
    pixels = (left - 2) * 16;
    render.x = pixels - pixels % 24 - 0xC;
    render.y = (top - 0x14) * 16;
    render.height = (bottom - top) * 16 - 0x18;
    render.stride = 0x200;
    render.width = 0x200 - render.x;
    TextBoxClear(&render);
    MsgArrowShow(0, 0);
}
