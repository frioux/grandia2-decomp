#include "common.h"
#include "field_matrix.h"
#include "field_msg.h"
#include "slots.h"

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

extern u8 gFieldMenuOpen;
extern u16 gMsgNotedTimer; /* frames until the noted message is closed */
extern u16 gMsgNotedId; /* that message's id */

s32 FogIsOn(void);
void FadeGet(f32 *a, f32 *b);
void MsgClose(void);
void MsgFrameUpdate(void);
void MsgFrameDraw(void);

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
