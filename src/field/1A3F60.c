#include "common.h"
#include "field_text.h"

extern s32 D_002397E0;
extern s32 D_002388E4;

void func_0019FE38(TextRender *render, s32 length);
void func_0019FA00(s32 file, void *slot, s32 offset, s32 size);

void func_001A3F60(u8 *entry) {
    TextRender r;

    r.texture = &D_002397E0;
    r.page = 0;
    r.width = 0x200;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x200;
    r.text = entry + 0xC;
    if (entry[0xC] != 0) {
        func_0019FE38(&r, 0x20);
    } else {
        func_0019FA00(D_002388E4, &D_002397E0, 0, 0x200);
    }
}
