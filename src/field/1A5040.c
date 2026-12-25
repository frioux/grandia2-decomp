#include "common.h"

typedef struct {
    u8 pad0[0x40];
    s16 item[6];
    u8 pad4C[0x20];
} Member;

extern Member *D_0023A360;

typedef struct {
    void *texture;
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 stride;
    u8 *text;
} TextRender;

typedef struct {
    u8 pad0[0x44];
    u8 name[0x28];
} Entry;

extern Entry *D_0023A37C;
extern s32 D_002388EC;
extern s32 D_002397E0;

void func_001A3FE0(s16 item, s32 row);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
void func_0019FE38(TextRender *render, s32 length);
void func_0019FA00(s32 file, void *slot, s32 offset, s32 size);

void func_001A5040(s32 member, s32 row) {
    Member *m = &D_0023A360[member];

    func_001A3FE0(m->item[0], row++);
    func_001A3FE0(m->item[1], row++);
    func_001A3FE0(m->item[2], row++);
    func_001A3FE0(m->item[3], row++);
    func_001A3FE0(m->item[4], row++);
    func_001A3FE0(m->item[5], row);
}

/* Draws the name of entry `index`, or a placeholder while variable 8 does not
 * pass the comparison with `value`. */
void func_001A50D0(s32 index, u16 value) {
    Entry *entry = D_0023A37C;

    entry += index;
    if (ScriptVarCompare(1, 8, value, 4) != 0) {
        func_0019FA00(D_002388EC, &D_002397E0, 0, 0x200);
    } else {
        TextRender r;

        r.texture = &D_002397E0;
        r.page = 0;
        r.width = 0x1E0;
        r.height = 0x18;
        r.x = 0;
        r.y = 0;
        r.stride = 0x200;
        r.text = entry->name;
        func_0019FE38(&r, 0x28);
    }
}
