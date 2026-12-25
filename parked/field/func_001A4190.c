#include "field_text.h"

/* PARKED at score 20: the row pointer is in a3 on the disc (here a2). func_001A4248 is the same with another draw call. */

typedef struct {
    u8 data[0x50];
} Row;

extern s32 D_002397D8;
extern s32 D_002397E0;
extern u8 D_002397E9;
extern u8 *D_0023A368;

void func_0019FE38(TextRender *render, s32 length);

void func_001A4190(s32 row, s32 page) {
    TextRender r;
    u8 *entry = D_0023A368 + row * 0x50;

    if (D_002397E9 != 0 && page == 0) {
        r.texture = &D_002397E0;
    } else {
        r.texture = &D_002397D8;
    }
    r.page = page;
    r.width = 0x1E0;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x200;
    
    r.text = entry + 0x12;
    func_0019FE38(&r, 0x28);
}
