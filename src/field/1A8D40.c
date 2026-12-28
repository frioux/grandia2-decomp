#include "common.h"
#include "field_debug.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    u32 colour;
} Corner;

/* Draws the grid. The colour passes through `x` in the second loop: nothing
 * reads it, and the disc's code needs it. */
void func_001A8D40(void) {
    Corner v[4];
    s32 i;
    f32 x;
    v[0].z = (v[1].z = (v[2].z = (v[3].z = 1.0f)));
    v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
    v[0].y = (v[1].y = 0.0f);
    v[2].y = (v[3].y = 480.0f);
    for (i = 1; i < 0x14; i++) {
        x = (i * 32.0f) - 1.0f;
        v[0].x = x;
        v[2].x = x;
        if (!(i & 1)) {
            x += 2.0f;
        } else {
            x += 1.0f;
        }
        v[1].x = (v[3].x = x);
        if (((i == 5) || (i == 10)) || (i == 15)) {
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFFC0C0C0)));
            v[1].x = (v[3].x = v[0].x + 2.0f);
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
        } else {
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
        }
    }
    v[0].x = (v[1].x = 0.0f);
    v[2].x = (v[3].x = 640.0f);
    for (i = 1; i < 0xF; i++) {
        x = (i * 32.0f) - 1.0f;
        v[0].y = x;
        v[2].y = x;
        if (i & 1) {
            x += 2.0f;
        } else {
            x += 1.0f;
        }
        v[1].y = (v[3].y = x);
        if ((i == 5) || (i == 10)) {
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFFC0C0C0)));
            v[1].y = (v[3].y = v[0].y + 2.0f);
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
            x = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
            v[0].colour = x;
        } else {
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
        }
    }
}

typedef struct {
    u8 pad0[0xA8];
    s32 cursor;
    s32 value;
} DebugOptions;

typedef struct {
    u8 pad0[0x20];
    u16 unk20;
    u8 pad22[0x660 - 0x22];
    s32 unk660;
    s32 unk664;
} SaveOptions;

extern DebugOptions D_002372C0;
extern u16 D_002397EC;
extern SaveOptions *D_0023A358;
extern u8 *D_0023A3D4;
extern s32 D_00246800;
extern s32 D_00246868[8];
extern s32 D_00246890;

void MsgPlaySound(s32 sound);
void func_001A58B0(s32 row);
void func_001A58D8(s32 row, s32 value);
void func_001A8D40(void);

void func_001A8FD8(void) {
    s32 cursor = D_002372C0.cursor;
    s32 value = D_002372C0.value;
    s32 i;

    if (D_00246800) {
        if (gFieldPad->pressed & 0x80) {
            D_0023A358->unk660++;
        }
        if (gFieldPad->pressed & 0x40) {
            D_0023A358->unk660--;
        }
        if (gFieldPad->pressed & 0x20) {
            D_0023A358->unk664++;
        }
        if (gFieldPad->pressed & 0x10) {
            D_0023A358->unk664--;
        }
        if (D_0023A358->unk660 < -0xF) {
            D_0023A358->unk660 = -0xF;
        }
        if (D_0023A358->unk660 > 0xF) {
            D_0023A358->unk660 = 0xF;
        }
        if (D_0023A358->unk664 < -0xF) {
            D_0023A358->unk664 = -0xF;
        }
        if (D_0023A358->unk664 > 0xF) {
            D_0023A358->unk664 = 0xF;
        }
        if (gFieldPad->pressed & 4) {
            D_00246800 = 0;
        }
        if (gFieldPad->pressed & 2) {
            D_00246800 = 0;
        }
        func_001A8D40();
        return;
    }
    if (gFieldPad->pressed & 0x20) {
        cursor++;
    } else if (gFieldPad->pressed & 0x10) {
        cursor--;
    } else if (gFieldPad->pressed & 0x80) {
        value = 1;
    } else if (gFieldPad->pressed & 0x40) {
        value = 0;
    }
    if (cursor < 0) {
        cursor = 3;
    }
    if (cursor >= 4) {
        cursor = 0;
    }
    if (gFieldPad->pressed & 0x30) {
        MsgPlaySound(1);
        func_001A58B0(cursor);
        value = D_00246868[cursor];
    }
    if (gFieldPad->pressed & 0xC0) {
        MsgPlaySound(1);
        func_001A58D8(cursor, value);
    }
    if ((gFieldPad->pressed & 4) && cursor == 3) {
        if (value == 1) {
            D_00246800 = value;
        }
        if (value == 0) {
            D_0023A358->unk660 = 0;
            D_0023A358->unk664 = 0;
        }
    }
    if (gFieldPad->pressed & 2) {
        MsgPlaySound(3);
        D_002397EC = 0xFFFF;
        if (D_00246890 != D_00246868[2]) {
            (*(void (**)(u8 *, s32, s32))0x10199C)(D_0023A3D4, 0, 0x4000);
            (*(void (**)(u8 *))0x101784)(D_0023A3D4);
            if (D_00246868[2] == 0) {
                (*(void (**)(s32))0x101788)(0);
                (*(void (**)(s32))0x102244)(0x4F525453);
            } else {
                (*(void (**)(s32))0x101788)(1);
                (*(void (**)(s32))0x102244)(0x4F4E4F4D);
            }
            (*(void (**)(void))0x101768)();
        }
        **(s32 **)0x10400C &= ~1;
        **(s32 **)0x10400C |= D_00246868[1];
        for (i = 0; i < 8; i++) {
            if (D_00246868[i] != 0) {
                D_0023A358->unk20 |= 1 << i;
            } else {
                D_0023A358->unk20 &= ~(1 << i);
            }
        }
    }
    D_002372C0.cursor = cursor;
    D_002372C0.value = value;
}
