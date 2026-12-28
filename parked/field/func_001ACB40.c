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
extern s32 gMenuState[];
extern s32 D_002386C0[];
extern s32 D_002386D4;
extern s32 D_002386D8;
extern s32 D_002386E8;
extern s32 D_002386F8;
extern s32 D_00238714;
extern u8 gMenuTextTexList[];
extern u16 gMenuPage;
extern Record *D_0023A390;

void func_0019F878(s32 text, u8 *window, s32 line, s32 flags);
void func_0019FA00(s32 text, u8 *window, s32 line, s32 flags);
void func_001A3EB8(void);
void func_001A3F60(Record *record, Entry *entry);
void func_001ACB18(s32 id);
u8 *func_00204360(s32 id);

void func_001ACB40(void) {
    s32 id = gMenuState[0xC8 / 4];
    s32 row = gMenuState[0xC0 / 4];
    Entry *entry = (Entry *)(func_00204360(id) + 0x14);

    switch (gMenuPage) {
    case 0xE000:
        func_0019FA00(D_002386C0[0xc / 4], gMenuTextTexList, 0x8, 0x80);
        func_0019FA00(D_002386C0[0x8 / 4], gMenuTextTexList, 0xc, 0x40);
        func_0019FA00(D_002386C0[0x4 / 4], gMenuTextTexList, 0x9, 0x80);
        func_0019FA00(D_002386C0[0x4c / 4], gMenuTextTexList, 0xd, 0x40);
        func_0019FA00(D_002386C0[0x0 / 4], gMenuTextTexList, 0xe, 0x100);
        func_0019F878(D_002386C0[0x1c / 4], gMenuTextTexList, 0xf, 0x100);
        func_001A3EB8();
        func_001ACB18(id);
    case 0xE001:
        func_0019FA00(D_002386C0[0x10 / 4], gMenuTextTexList, 0x6, 0x200);
        if (gMenuPage == 0xE000) {
            func_0019FA00(D_002386C0[0x30 / 4], gMenuTextTexList, 0xb, 0x80);
        } else {
            func_0019FA00(D_002386C0[0x34 / 4], gMenuTextTexList, 0xb, 0x80);
        }
        break;
    case 0xE010:
    case 0xE011:
        if (D_0023A390[row].kind == 0) {
            func_0019FA00(D_002386D8, gMenuTextTexList, 6, 0x200);
            D_002372A8 = 1;
        } else if (entry->level < 0x82) {
            func_0019FA00(D_002386F8, gMenuTextTexList, 6, 0x200);
            gMenuPage = (gMenuPage | 2) & 0xF00F;
        } else {
            func_0019FA00(D_002386D4, gMenuTextTexList, 6, 0x200);
            D_002372A8 = 0;
        }
        break;
    case 0xE800:
        func_001A3F60(&D_0023A390[row], entry);
        func_0019FA00(D_002386C0[0x20 / 4], gMenuTextTexList, 0x8, 0x80);
        func_0019FA00(D_002386C0[0x8 / 4], gMenuTextTexList, 0xc, 0x40);
        func_0019FA00(D_002386C0[0x4 / 4], gMenuTextTexList, 0x9, 0x80);
        func_0019FA00(D_002386C0[0x4c / 4], gMenuTextTexList, 0xd, 0x40);
        func_0019FA00(D_002386C0[0x0 / 4], gMenuTextTexList, 0xe, 0x100);
        func_0019F878(D_002386C0[0x2c / 4], gMenuTextTexList, 0xf, 0x100);
        func_0019FA00(D_002386C0[0x24 / 4], gMenuTextTexList, 0x6, 0x200);
        func_0019FA00(D_002386C0[0x30 / 4], gMenuTextTexList, 0xb, 0x80);
        func_001ACB18(id);
        break;
    case 0xE810:
        func_0019FA00(D_002386E8, gMenuTextTexList, 6, 0x200);
        break;
    case 0xE002:
    case 0xE003:
        func_0019FA00(D_002386F8, gMenuTextTexList, 6, 0x200);
        break;
    case 0xE020:
    case 0xE021:
        func_0019FA00(D_00238714, gMenuTextTexList, 6, 0x200);
        break;
    }
}
