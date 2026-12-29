#include "common.h"
#include "field_msg.h"
#include "field_debug.h"
#include "slots.h"

f32 InvSqrt(f32 x);

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisH(f32 *in, f32 *out) {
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

typedef struct {
    u8 pad0[8];
    f32 x, y, z;
} IconPos;

typedef struct {
    u8 pad0[2];
    s16 id;
    s8 type;
    s8 subType;
    s16 flag;
    s16 attr;
    u8 padA[6];
    IconPos *at;
} Icon;

extern s32 gDebugIconCursor;
extern s32 gDebugIconCursorLine;
extern s32 gDebugIconIndex;
extern Icon *FldTreasureGet(s16);

/* the Icons page: one treasure icon's record */
void DebugIconPage(void) {
    Icon *icon;

    if (gFieldPad->held & PAD_Y) {
        gDebugIconCursor = 0;
        gDebugIconCursorLine = 0;
        if (gFieldPad->pressed & PAD_LEFT) {
            gDebugIconIndex -= 1;
        }
        if (gFieldPad->pressed & PAD_RIGHT) {
            gDebugIconIndex += 1;
        }
        if (gDebugIconIndex < 0) {
            gDebugIconIndex = 0;
        }
    }
    njPrint(0xA0002, STR_0023FB00);
    njPrintC((gDebugIconCursorLine + 5) | 0x10000, STR_0023FB08);
    njPrint(0xA0003, STR_0023FB10, gDebugIconIndex);
    icon = FldTreasureGet(gDebugIconIndex);
    if (icon == 0) {
        gDebugIconIndex -= 1;
    } else {
        f32 x, y, z;

        njPrint(0x20005, STR_0023FB20, icon->id);
        njPrint(0x20006, STR_0023FB30, icon->type);
        njPrint(0x20007, STR_0023FB40, icon->subType);
        njPrint(0x20008, STR_0023FB50, icon->flag);
        njPrint(0x20009, STR_0023FB60, icon->attr);
        x = icon->at->x;
        y = icon->at->y;
        z = icon->at->z;
        njPrint(0x2000A, STR_0023FB70, x, y, z);
    }
}
/* reads a whole file to `to`; -1 if it cannot be opened, -2 if the read fails */
s32 FileLoadByName(char *name, s32 mode, void *to) {
    union {
        s32 words[4];
        char bytes[16];
    } info; /* a union, or the third argument is copied later */
    s32 failed;
    s32 file;
    s32 result;

    file = (*(s32 (**)(char *, s32))gdFsOpenSlot)(name, mode);
    result = -1;
    if (file != 0) {
        (*(s32 (**)(s32, s32 *))gdFsGetFileSizeSlot)(file, info.words);
        info.words[0] = (info.words[0] + 0x7FF) >> 11;
        failed = (*(s32 (**)(s32, s32, void *))gdFsReadSlot)(file, info.words[0], to);
        (*(s32 (**)(s32))gdFsCloseSlot)(file);
        result = failed ? -2 : 0;
    }
    return result;
}
