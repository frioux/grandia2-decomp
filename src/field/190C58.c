#include "common.h"
#include "field_msg.h"
#include "field_debug.h"

f32 func_00214870(f32 x);

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisH(f32 *in, f32 *out) {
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

typedef struct {
    u8 pad0[8];
    f32 x, y, z;
} IconPos;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s8 unk4;
    s8 unk5;
    s16 unk6;
    s16 unk8;
    u8 padA[6];
    IconPos *at;
} Icon;

extern s32 D_00236CA8;
extern s32 D_00236CB0;
extern s32 D_00236CB4;
extern Icon *func_001F3BD0(s16);

void DebugIconPage(void) {
    Icon *icon;

    if (gFieldPad->held & 0x200) {
        D_00236CA8 = 0;
        D_00236CB0 = 0;
        if (gFieldPad->pressed & 0x40) {
            D_00236CB4 -= 1;
        }
        if (gFieldPad->pressed & 0x80) {
            D_00236CB4 += 1;
        }
        if (D_00236CB4 < 0) {
            D_00236CB4 = 0;
        }
    }
    DebugPrintf(0xA0002, STR_0023FB00);
    DebugPuts((D_00236CB0 + 5) | 0x10000, STR_0023FB08);
    DebugPrintf(0xA0003, STR_0023FB10, D_00236CB4);
    icon = func_001F3BD0(D_00236CB4);
    if (icon == 0) {
        D_00236CB4 -= 1;
    } else {
        f32 x, y, z;

        DebugPrintf(0x20005, STR_0023FB20, icon->unk2);
        DebugPrintf(0x20006, STR_0023FB30, icon->unk4);
        DebugPrintf(0x20007, STR_0023FB40, icon->unk5);
        DebugPrintf(0x20008, STR_0023FB50, icon->unk6);
        DebugPrintf(0x20009, STR_0023FB60, icon->unk8);
        x = icon->at->x;
        y = icon->at->y;
        z = icon->at->z;
        DebugPrintf(0x2000A, STR_0023FB70, x, y, z);
    }
}
s32 FileLoadByName(char *name, s32 mode, void *to) {
    union {
        s32 words[4];
        char bytes[16];
    } info; /* a union, or the third argument is copied later */
    s32 failed;
    s32 file;
    s32 result;

    file = (*(s32 (**)(char *, s32))0x100384)(name, mode);
    result = -1;
    if (file != 0) {
        (*(s32 (**)(s32, s32 *))0x100354)(file, info.words);
        info.words[0] = (info.words[0] + 0x7FF) >> 11;
        failed = (*(s32 (**)(s32, s32, void *))0x10038C)(file, info.words[0], to);
        (*(s32 (**)(s32))0x100308)(file);
        result = failed ? -2 : 0;
    }
    return result;
}
