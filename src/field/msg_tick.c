/*
 * The message system's frame: ticking, drawing, its buffer, closing, and
 * reading and writing script variables.
 */
#include "common.h"
#include "field_vec.h"
#include "field_msg.h"
#include "slots.h"

extern u8 gFieldMenuOpen;
extern u16 gMsgNotedTimer; /* frames until the noted message is closed */
extern u16 gMsgNotedId; /* that message's id */
extern u8 gMsgTextPage;
extern u8 gMsgTextPageShown;
extern s32 gMsgBuiltBuffer;
extern u8 *gScriptVars; /* the script variables */
extern u8 gMsgBoxKind;  /* kind of the open box */
extern u8 *gMsgCursor; /* command or character being read */

s32 FogIsOn(void);
void FadeGet(s32 *color, f32 *alpha);
void MsgBoxDrawPrompts(void);
void MsgTileGridDraw(void);
void MsgDrawPortraits(void);
void MsgDrawPageCursor(void);
void MsgWinUpdate(void);
extern void MsgSoundState();
extern void MsgUpdate();
extern void MsgScriptTick();
extern void MsgHighlightClear();
extern s32 FieldHeapAlloc(s32);
void MsgTextClear(s32 which);
void MsgBoxesClose(void);
void MsgPortraitsInit(void);

void MsgClose(void);
void MsgFrameUpdate(void);
void MsgFrameDraw(void);
extern void MsgFrameEnd();
void MsgCloseHook(void);

void VecAddDir(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDir(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDir(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDir(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

/* turn a quarter turn about y */
void VecRotateQuarterDir(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDir(f32 *v) {
    f32 s;

    s = InvSqrt(VuVecDot(v, v));
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

void VecAddPoint(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPoint(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXW(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScale(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMid(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAdd(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSub(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMul(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopy(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

/* turn a quarter turn about y */
void VecRotateQuarter(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalize(f32 *v) {
    f32 s;

    s = InvSqrt(VuVecDot(v, v));
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

void VecCross(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDot(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxis(f32 *in, f32 *out) {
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

/* runs and draws the message window for one frame, except over menus and fades */
void MsgTick(void) {
    f32 color;
    f32 rate;

    njTextureFilterMode(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    if (FogIsOn() != 0) {
        (*(s32 (**)(void))njFogDisableSlot)();
    }
    if (gFieldMenuOpen == 1 || gFieldMenuOpen == 3) {
        if (FogIsOn() != 0) {
            (*(s32 (**)(void))njFogEnableSlot)();
        }
        return;
    }
    if ((gMsg.id & 0xF000) != 0x1000 && (gMsg.id & 0xF000) != 0xF000) {
        FadeGet(&color, &rate);
        if (rate != 1.0f && rate != 0.0f) {
            if (FogIsOn() != 0) {
                (*(s32 (**)(void))njFogEnableSlot)();
            }
            return;
        }
    }
    if (gMsgNotedTimer != 0) {
        gMsgNotedTimer--;
        if (gMsgNotedTimer == 0) {
            if (gMsg.id == gMsgNotedId) {
                MsgClose();
            }
            gMsgNotedId = MSG_NONE;
        } else if (gMsg.id == MSG_NONE) {
            gMsgNotedTimer = 0;
            gMsgNotedId = gMsg.id;
        }
    }
    MsgFrameUpdate();
    MsgFrameDraw();
    if (FogIsOn() != 0) {
        (*(s32 (**)(void))njFogEnableSlot)();
    }
}

/* Once a box has closed, gives the field its controls back. */
void MsgFrameEnd(void) {
    gMsgTextPageShown = gMsgTextPage;
    if ((gBoxes[0].flags & 4) || (gBoxes[1].flags & 4)) {
        MsgBoxDrawPrompts();
        MsgTileGridDraw();
        if (!EvtScnrFlagGet(0x8D8)) {
            MsgDrawPortraits();
            MsgDrawPageCursor();
        }
    }
}

void MsgFrameUpdate(void) {
    MsgScriptTick();
    MsgUpdate();
    MsgWinUpdate();
    MsgSoundState();
}

void MsgFrameDraw(void) {
    MsgHighlightClear();
    MsgFrameEnd();
}

void MsgBufferAlloc(void) {
    if (gMsgBuiltBuffer == 0) {
        gMsgBuiltBuffer = FieldHeapAlloc(0x400);
    }
}

void MsgCloseHook(void) {
}

/* Ends the message: the script is over and the window and boxes close. */
void MsgClose(void) {
    gMsgCursor = (u8 *)-1;
    gWin.state = WIN_CLOSED;
    gMsg.flags |= MSG_SCRIPT_DONE;
    gMsgBoxKind = 0xFF;
    MsgTextClear(0);
    if ((gBoxes[0].flags & BOX_CLOSING) || (gBoxes[1].flags & BOX_CLOSING)) {
        MsgBoxesClose();
        MsgPortraitsInit();
        MsgWinUpdate();
    }
    MsgCloseHook();
}

/* The value of the variable of 1, 2 or 4 bytes at `offset`. The third
 * argument is only the result's initial value: other widths return it. */
u32 ScriptVarRead(u8 width, u16 offset, u32 value) {
    switch (width) {
    case 0:
        value = gScriptVars[offset];
        break;
    case 1:
        value = gScriptVars[offset] << 8;
        value |= gScriptVars[offset + 1];
        break;
    case 2:
        value = gScriptVars[offset] << 24;
        value |= gScriptVars[offset + 1] << 16;
        value |= gScriptVars[offset + 2] << 8;
        value |= gScriptVars[offset + 3];
        break;
    }
    return value;
}

/* Compares a variable with `value`; `op` picks the comparison. */
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op) {
    u32 variable;

    switch (width) {
    case 0:
        variable = gScriptVars[offset];
        break;
    case 1:
        variable = gScriptVars[offset] << 8;
        variable |= gScriptVars[offset + 1];
        break;
    case 2:
        variable = gScriptVars[offset] << 24;
        variable |= gScriptVars[offset + 1] << 16;
        variable |= gScriptVars[offset + 2] << 8;
        variable |= gScriptVars[offset + 3];
        break;
    }
    switch (op) {
    case 0:
        return variable == value;
    case 1:
        return variable != value;
    case 2:
        return value < variable;
    case 3:
        return variable >= value;
    case 4:
        return variable < value;
    case 5:
        return value >= variable;
    }
    return 0;
}

void ScriptVarWrite(u8 width, u16 offset, u32 value) {
    switch (width) {
    case 0:
        gScriptVars[offset] = value;
        break;
    case 1:
        gScriptVars[offset] = value >> 8;
        gScriptVars[offset + 1] = value;
        break;
    case 2:
        gScriptVars[offset] = value >> 24;
        gScriptVars[offset + 1] = value >> 16;
        gScriptVars[offset + 2] = value >> 8;
        gScriptVars[offset + 3] = value;
        break;
    }
}
