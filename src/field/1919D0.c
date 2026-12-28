#include "common.h"
#include "field_msg.h"
#include "slots.h"

f32 func_001919D0(void *arg0, void *arg1) {
    return (*(f32 *)((u8 *)(arg0) + 0) * *(f32 *)((u8 *)(arg1) + 0)) + (*(f32 *)((u8 *)(arg0) + 4) * *(f32 *)((u8 *)(arg1) + 4)) + (*(f32 *)((u8 *)(arg0) + 8) * *(f32 *)((u8 *)(arg1) + 8));
}

f32 func_00214870(f32 x);

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxis(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = func_00214870(lengthSq);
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

s32 func_002220D8(void);
void func_00222518(f32 *a, f32 *b);
void MsgClose(void);
void func_00191D40(void);
void func_00191D70(void);

void MsgTick(void) {
    f32 unk0;
    f32 rate;

    njTextureFilterMode(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    if (func_002220D8() != 0) {
        (*(s32 (**)(void))njFogDisableSlot)();
    }
    if (gFieldMenuOpen == 1 || gFieldMenuOpen == 3) {
        goto skip;
    }
    if ((gMsg.id & 0xF000) != 0x1000 && (gMsg.id & 0xF000) != 0xF000) {
        func_00222518(&unk0, &rate);
        if (rate != 1.0f && rate != 0.0f) {
        skip:
            if (func_002220D8() != 0) {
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
    func_00191D40();
    func_00191D70();
    if (func_002220D8() != 0) {
        (*(s32 (**)(void))njFogEnableSlot)();
    }
}
