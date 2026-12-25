#include "field_text.h"

/* PARKED at score 370: the entry offset is built in t0 on the disc (here t1) and earlier. */

extern s32 D_002397E0;
extern s32 D_002388EC;

typedef struct {
    u8 pad0[0x44];
    u8 name[0x28];
} Entry; /* 0x6C bytes */

extern Entry *D_0023A37C;

s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
void func_0019FE38(TextRender *render, s32 length);
void func_0019FA00(s32 file, void *slot, s32 offset, s32 size);

void func_001A50D0(s32 member, u16 value) {
    Entry *m = &D_0023A37C[member];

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
        r.text = m->name;
        func_0019FE38(&r, 0x28);
    }
}
