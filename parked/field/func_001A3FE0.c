#include "field_text.h"

/* PARKED at score 10: the item pointer is built in t0 on the disc (here a2). */

typedef struct {
    u8 name[0x3A];
    s8 type;
    u8 pad3B[0xD];
    u32 target;
    u8 pad4C[4];
} Item;

extern Item *D_0023A368;
extern u16 D_002397EC;
extern s32 D_00239830;
extern s32 D_002397D8;
extern u8 D_00236DF9; /* text colour */

void func_0019FE38(TextRender *render, s32 length);

void func_001A3FE0(s32 item, s32 page) {
    TextRender r;
    Item *e = &D_0023A368[item];

    if (D_002397EC == 0) {
        if (e->target != 0xFFFFFFFF && (e->type == 1 || e->type == 3 || e->type == 0xD)) {
            D_00236DF9 = 0xF;
        } else {
            D_00236DF9 = 0xE;
        }
    }
    if (D_00239830 != -1 && (D_00239830 & 0xFF) == 0) {
        D_00236DF9 = 0xE;
    }
    r.texture = &D_002397D8;
    r.page = page;
    r.width = 0xD8;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x100;
    r.text = e;
    func_0019FE38(&r, 0x12);
    D_00236DF9 = 0xF;
}
