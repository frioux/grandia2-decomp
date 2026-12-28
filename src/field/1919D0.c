#include "common.h"
#include "field_msg.h"

f32 VecDot(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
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
    (*(f32 (**)(f32))0x101994)(lengthSq);
    angle = (*(f32 (**)(f32))0x101904)(-z);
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
extern u16 D_00236E0C; /* frames until the noted message is closed */
extern u16 D_00236E0E; /* that message's id */

s32 func_002220D8(void);
void func_00222518(f32 *a, f32 *b);
void MsgClose(void);
void MsgFrameUpdate(void);
void MsgFrameDraw(void);

void MsgTick(void) {
    f32 unk0;
    f32 rate;

    (*(s32 (**)(s32))0x100A68)(0);
    (*(void (**)(s32, s32))0x100588)(0, 8);
    (*(void (**)(s32, s32))0x100588)(1, 6);
    if (func_002220D8() != 0) {
        (*(s32 (**)(void))0x10066C)();
    }
    if (gFieldMenuOpen == 1 || gFieldMenuOpen == 3) {
        goto skip;
    }
    if ((gMsg.id & 0xF000) != 0x1000 && (gMsg.id & 0xF000) != 0xF000) {
        func_00222518(&unk0, &rate);
        if (rate != 1.0f && rate != 0.0f) {
        skip:
            if (func_002220D8() != 0) {
                (*(s32 (**)(void))0x100670)();
            }
            return;
        }
    }
    if (D_00236E0C != 0) {
        D_00236E0C--;
        if (D_00236E0C == 0) {
            if (gMsg.id == D_00236E0E) {
                MsgClose();
            }
            D_00236E0E = MSG_NONE;
        } else if (gMsg.id == MSG_NONE) {
            D_00236E0C = 0;
            D_00236E0E = gMsg.id;
        }
    }
    MsgFrameUpdate();
    MsgFrameDraw();
    if (func_002220D8() != 0) {
        (*(s32 (**)(void))0x100670)();
    }
}
