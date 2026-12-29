#include "common.h"
#include "field_msg.h"
#include "slots.h"

f32 FieldInvSqrt(f32 x);

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void func_002338A0(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = FieldInvSqrt(lengthSq);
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

extern void *FieldHeapAlloc(s32);
extern void *D_00239890;

void func_002339C8(s32 arg0) {
    void *new_var3; /* matching quirk */
    void (*new_var2)(void *, s32); /* matching quirk */
    void (*new_var)(s32, s32); /* matching quirk */
    D_00239890 = (new_var3 = FieldHeapAlloc(0x8800));
    new_var2 = *((void (**)(void *, s32)) njInitTextureSlot);
    new_var2(D_00239890, 0x200);
    new_var = *((void (**)(s32, s32)) njInitTextureBufferSlot);
    new_var(arg0, 0x1000);
}
