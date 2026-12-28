#include "common.h"

extern s16 D_0023AF1C;
extern f32 D_0023AF38;
extern f32 D_0023AF40;
extern f32 D_0023AF44;
extern f32 D_0023AF48;
extern s32 func_002220D8(void);

void func_0021A890(s32 arg0, s32 arg1) {
    s32 flags = D_0023AF1C;

    if (flags & 8) {
        (*(void (**)(void))0x10080C)();
    }
    if (flags & 0x20) {
        if (func_002220D8() != 0) {
            (*(void (**)(void))0x100670)();
        }
        if (arg1 != 0) {
            (*(void (**)(f32, f32, f32))0x10334C)(D_0023AF38 * D_0023AF40, D_0023AF38 * D_0023AF44, D_0023AF38 * D_0023AF48);
        }
    }
}

extern s16 D_0023AF1E;
extern s16 D_0023AF20;
extern s8 D_0023AF17;
extern s8 D_0023AF18;
extern s8 D_0023AF19;
extern s32 D_0023AFE8;
extern void func_0021AC10(s32);

void func_0021A940(void *obj, s32 keep) {
    s32 flags = (s16)*(u16 *)&D_0023AF1C;

    if (flags & 8) {
        {
            u32 flat = flags & 0x10;

            func_0021AC10(flat > 0);
        }
    }
    if (flags & 4) {
        (*(void (**)(s32))0x103358)(0);
    }
    if (flags & 0x300) {
        D_0023AF19 = (((flags >> 8) & 3) - 1) << 1;
    }
    if (flags & 0x20) {
        switch (D_0023AF19 >> 1) {
        case 0:
            (*(void (**)(f32, f32))0x1004E0)(0.0f, 1.0f);
            (*(void (**)(f32, f32, f32))0x1004DC)(1.0f, 1.0f, 1.0f);
            break;
        case 1:
            (*(void (**)(f32, f32, f32))0x10050C)(0.0f, 0.0f, 0.0f);
            (*(void (**)(f32, f32))0x100514)(0.0f, 1.0f);
            (*(void (**)(f32, f32, f32))0x100510)(1.0f, 1.0f, 1.0f);
            break;
        case 2:
            (*(void (**)(f32, f32, f32))0x10334C)(1.0f, 1.0f, 1.0f);
            (*(void (**)(s32, s32))0x10338C)(0, 0);
            (*(void (**)(s32, s32))0x1033B8)(0, 0);
            break;
        }
        D_0023AF19 &= 6;
        (*(void (**)(void))0x10066C)();
        D_0023AFE8 = 0;
    } else if (flags & 0x40) {
        if (keep != 0) {
            (*(void (**)(s32, s32))0x10338C)(0, 0);
            (*(void (**)(s32, s32))0x1033B8)(0, 0);
            D_0023AF19 = 4;
        } else {
            (*(void (**)(f32, f32))0x1004E0)(0.0f, D_0023AF38);
            (*(void (**)(f32, f32, f32))0x1004DC)(D_0023AF40, D_0023AF44, D_0023AF48);
            D_0023AF19 = 0;
        }
        D_0023AFE8 = 0;
    } else {
        if (flags & 0xC00) {
            s32 mode = (flags >> 10) & 2;

            D_0023AF18 = mode;
            if (mode != 0) {
                D_0023AF19 |= 1;
            }
        }
        if (flags & 0x3000) {
            D_0023AF1E = (flags >> 12) & 3;
            D_0023AF17 = 1;
        }
        if (flags & 0xC000) {
            D_0023AF20 = (flags >> 14) & 3;
        }
    }
}
