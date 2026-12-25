#include "common.h"

typedef struct {
    u16 u;
    u16 texture;
} Cell;

typedef struct {
    s32 unk0;
    s32 unk4;
    u32 *texture;
} TexRef;

typedef struct {
    TexRef *textures;
    u32 count;
} TexRefs;

typedef struct {
    u16 unk0;
    u16 height;
    u16 width;
    u16 unk6;
    s32 unk8;
    TexRefs *refs;
    Cell *cells;
    u8 pad14[0x44];
    u32 attr;
} Sheet;

extern void __th_PolygonEntry(u32 *, s32, Sheet *, u32, s32);

void func_00258A78(Sheet *sheet) {
    u32 i;
    s32 j;
    s32 flags;

    flags = 0;
    if ((sheet->attr & 0x2100000) != 0) flags |= 2;
    for (i = 0; i < sheet->refs->count; i++) {
        for (j = 0; j < sheet->width * sheet->height; j++) {
            if (sheet->cells[j].texture == i) {
                __th_PolygonEntry(sheet->refs->textures[i].texture, 9, sheet, i, flags);
                break;
            }
        }
    }
}
