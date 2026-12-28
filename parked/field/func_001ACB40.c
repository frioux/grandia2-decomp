/* PARKED at score 10: in case 0xE001 the disc loads the two addresses in the
 * other order. */
#include "common.h"

typedef struct {
    u8 pad0[0x26];
    u16 level;
} Entry;

typedef struct {
    s32 kind;
    u8 pad4[0x38];
} Record;

extern s32 D_002372A8;
extern s32 D_002372C0[];
extern s32 D_002386C0[];
extern s32 D_002386D4;
extern s32 D_002386D8;
extern s32 D_002386E8;
extern s32 D_002386F8;
extern s32 D_00238714;
extern u8 D_002397D8[];
extern u16 D_002397EC;
extern Record *D_0023A390;

void TextDrawSjis(s32 text, u8 *window, s32 line, s32 flags);
void TextDrawSjisProportional(s32 text, u8 *window, s32 line, s32 flags);
void MenuDrawHelp(void);
void MenuDrawEntryName(Record *record, Entry *entry);
void func_001ACB18(s32 id);
u8 *func_00204360(s32 id);

void func_001ACB40(void) {
    s32 id = D_002372C0[0xC8 / 4];
    s32 row = D_002372C0[0xC0 / 4];
    Entry *entry = (Entry *)(func_00204360(id) + 0x14);

    switch (D_002397EC) {
    case 0xE000:
        TextDrawSjisProportional(D_002386C0[0xc / 4], D_002397D8, 0x8, 0x80);
        TextDrawSjisProportional(D_002386C0[0x8 / 4], D_002397D8, 0xc, 0x40);
        TextDrawSjisProportional(D_002386C0[0x4 / 4], D_002397D8, 0x9, 0x80);
        TextDrawSjisProportional(D_002386C0[0x4c / 4], D_002397D8, 0xd, 0x40);
        TextDrawSjisProportional(D_002386C0[0x0 / 4], D_002397D8, 0xe, 0x100);
        TextDrawSjis(D_002386C0[0x1c / 4], D_002397D8, 0xf, 0x100);
        MenuDrawHelp();
        func_001ACB18(id);
    case 0xE001:
        TextDrawSjisProportional(D_002386C0[0x10 / 4], D_002397D8, 0x6, 0x200);
        if (D_002397EC == 0xE000) {
            TextDrawSjisProportional(D_002386C0[0x30 / 4], D_002397D8, 0xb, 0x80);
        } else {
            TextDrawSjisProportional(D_002386C0[0x34 / 4], D_002397D8, 0xb, 0x80);
        }
        break;
    case 0xE010:
    case 0xE011:
        if (D_0023A390[row].kind == 0) {
            TextDrawSjisProportional(D_002386D8, D_002397D8, 6, 0x200);
            D_002372A8 = 1;
        } else if (entry->level < 0x82) {
            TextDrawSjisProportional(D_002386F8, D_002397D8, 6, 0x200);
            D_002397EC = (D_002397EC | 2) & 0xF00F;
        } else {
            TextDrawSjisProportional(D_002386D4, D_002397D8, 6, 0x200);
            D_002372A8 = 0;
        }
        break;
    case 0xE800:
        MenuDrawEntryName(&D_0023A390[row], entry);
        TextDrawSjisProportional(D_002386C0[0x20 / 4], D_002397D8, 0x8, 0x80);
        TextDrawSjisProportional(D_002386C0[0x8 / 4], D_002397D8, 0xc, 0x40);
        TextDrawSjisProportional(D_002386C0[0x4 / 4], D_002397D8, 0x9, 0x80);
        TextDrawSjisProportional(D_002386C0[0x4c / 4], D_002397D8, 0xd, 0x40);
        TextDrawSjisProportional(D_002386C0[0x0 / 4], D_002397D8, 0xe, 0x100);
        TextDrawSjis(D_002386C0[0x2c / 4], D_002397D8, 0xf, 0x100);
        TextDrawSjisProportional(D_002386C0[0x24 / 4], D_002397D8, 0x6, 0x200);
        TextDrawSjisProportional(D_002386C0[0x30 / 4], D_002397D8, 0xb, 0x80);
        func_001ACB18(id);
        break;
    case 0xE810:
        TextDrawSjisProportional(D_002386E8, D_002397D8, 6, 0x200);
        break;
    case 0xE002:
    case 0xE003:
        TextDrawSjisProportional(D_002386F8, D_002397D8, 6, 0x200);
        break;
    case 0xE020:
    case 0xE021:
        TextDrawSjisProportional(D_00238714, D_002397D8, 6, 0x200);
        break;
    }
}
