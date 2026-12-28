#include "common.h"
#include "field_msg.h"
#include "field_debug.h"

f32 func_00214870(f32 x);

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisF(f32 *in, f32 *out) {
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
void func_00191D40(void);
void func_00191D70(void);

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s16 id;
    u8 pad6[2];
    s16 frame;
    u8 padA[0xA];
    f32 position[3];
    u8 pad20[0x30];
    f32 rotation[3];
} Motion;

extern char *D_00236B40[];
extern s32 D_00236B48; /* shown or not */
extern s32 D_00236B4C; /* row */
extern s32 D_00236B50; /* first listed */
extern s32 D_00236B54; /* cursor line */
extern s32 D_2465F0[];
extern Motion *SndGetEmitter(s32);
extern s32 SndGetEmitterCount(void);

static __inline__ s32 Listed(s32 index, s32 count) {
    return index < count;
}

/* "MOTION": lists the motions that are playing, four at a time */
void DebugMotionPage(void) {
    Motion *motion;
    s32 count;
    s32 i;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236B4C -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            D_00236B4C -= 1;
        }
        if (D_00236B4C >= 3) {
            D_00236B4C = 0;
        }
        if (D_00236B4C < 0) {
            D_00236B4C = 2;
        }
        switch (D_00236B4C) {
        case 0:
            D_00236B54 = 0;
            if (gFieldPad->pressed & 0xC0) {
                if (D_00236B48 != 0) {
                    D_00236B48 = 0;
                } else {
                    D_00236B48 = 1;
                }
            }
            break;
        case 1:
            D_00236B54 = D_00236B4C;
            if (gFieldPad->pressed & 0x80) {
                D_00236B50 += 1;
            }
            if (gFieldPad->pressed & 0x40) {
                D_00236B50 -= 1;
                if (D_00236B50 < 0) {
                    D_00236B50 = 0;
                }
            }
            break;
        case 2:
            D_00236B54 = D_00236B4C;
            break;
        }
    }
    count = SndGetEmitterCount();
    DebugPuts(0x20003, STR_0023DDF8);
    DebugPrintf(0xF0003, STR_0023DE08, count);
    DebugPuts((D_00236B54 + 4) | 0x10000, STR_0023DE18);
    DebugPuts(0x20004, STR_0023DE20);
    DebugPuts(0xC0004, D_00236B40[D_00236B48]);
    DebugPuts(0x20005, STR_0023DE30);
    for (i = 0; i < 4 && Listed(D_00236B50 + i, count); i++) {
        s32 line = i * 5 + 7;

        motion = SndGetEmitter(D_00236B50 + i);
        if (motion != NULL) {
            (*(void (**)(s16, s32 *))0x10222C)(motion->id, D_2465F0);
            DebugPrintf(line | 0x20000, STR_0023DE40, D_00236B50 + i);
            DebugPrintf(line | 0xA0000, STR_0023DE50, motion->frame);
            DebugPrintf(line | 0x140000, STR_0023DE60, motion->unk2);
            DebugPrintf(line | 0x220000, STR_0023DE70, motion->id);
            DebugPrintf((line + 1) | 0x20000, STR_0023DE80, motion->position[0], motion->position[1],
                        motion->position[2]);
            DebugPrintf((line + 2) | 0x20000, STR_0023DEA0, motion->rotation[0], motion->rotation[1],
                        motion->rotation[2]);
            DebugPrintf((line + 3) | 0x20000, STR_0023DEC0, D_2465F0[1]);
        }
    }
}
