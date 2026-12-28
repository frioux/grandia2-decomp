#include "common.h"

typedef struct {
    s8 unk0;
    u8 pad1;
    u16 unk2;
} Slot;

typedef struct {
    Slot slots[6];
} Row;

extern s32 gMenuState[]; /* the menu's cursors */
extern s32 D_002373A0[];
extern s32 D_00238788;
extern s32 D_00238800[];
extern s32 D_00238808;
extern s32 D_00238858[];
extern u8 gMenuTextTexList[];
extern u8 gMenuHeadingTexList[];
extern u16 gMenuPage;
extern Row *D_0023A380;
extern s32 D_002468C0[];
extern s32 D_00246908[];
extern s32 D_00246900; /* entries in D_002468C0 */
extern s32 D_00246A70; /* entries in D_00246908 */

void func_0019FA00(s32 text, u8 *window, s32 line, s32 flags);
void func_0019F878(s32 text, u8 *window, s32 line, s32 flags);
void func_001A3FE0(s32 member, s32 row);
void func_001A4248(s32 member, s32 row);
void func_001A4E50(s32 member, s32 index);
void func_001A4FC8(s32 member, s32 page, s32 count, s32 arg);
void func_001A50D0(s8 arg0, u16 arg1);
void func_001A5180(s32 member, s32 row);
void func_001A5618(s32 member, s32 index);
void func_001A5818(s32 member, s32 arg1, s32 arg2);

void func_001AC0B0(void) {
    s32 offset = gMenuState[0x74 / 4];
    s32 slot = gMenuState[0x64 / 4];
    s32 first = gMenuState[0x68 / 4];
    s32 index = gMenuState[0x6C / 4];
    s32 second = gMenuState[0x70 / 4];
    s32 member = D_002373A0[gMenuState[0x60 / 4]];
    Row *row = D_0023A380;
    s32 i;

    row += member + 1;
    switch (gMenuPage) {
    case 0x4000:
        func_0019FA00(D_00238788, gMenuTextTexList, 0, 0x100);
        func_0019FA00(D_00238858[0], gMenuTextTexList, 1, 0x100);
        func_0019FA00(D_00238858[3], gMenuHeadingTexList, 0, 0x200);
        break;
    case 0x4010:
        func_0019FA00(D_00238858[0], gMenuTextTexList, 1, 0x100);
        func_0019FA00(D_00238800[0], gMenuTextTexList, 0xF, 0x80);
        func_001A5180(member, 4);
        func_001A50D0(row->slots[slot].unk0, row->slots[slot].unk2);
        break;
    case 0x4100:
        func_0019FA00(D_00238788, gMenuTextTexList, 0, 0x100);
        func_0019FA00(D_00238858[1], gMenuTextTexList, 1, 0x100);
        func_0019FA00(D_00238858[4], gMenuHeadingTexList, 0, 0x200);
        for (i = 0; i < D_00246A70; i++) {
            if (D_00246908[i] != 0) {
                func_001A3FE0(D_00246908[i], i + 4);
            }
        }
        break;
    case 0x4110:
        func_0019FA00(D_00238858[1], gMenuTextTexList, 1, 0x100);
        func_0019FA00(D_00238858[6], gMenuTextTexList, 3, 0x100);
        func_0019FA00(D_00238808, gMenuTextTexList, 0xF, 0x80);
        func_001A3FE0(D_00246908[first], 2);
        func_001A4248(D_00246908[first], 0xE);
        func_001A5818(D_00246908[first], 0, 4);
        func_001A5618(D_00246908[first], index);
        break;
    case 0x4200:
        func_0019FA00(D_00238788, gMenuTextTexList, 0, 0x100);
        func_0019FA00(D_00238858[2], gMenuTextTexList, 1, 0x100);
        func_0019FA00(D_00238858[5], gMenuHeadingTexList, 0, 0x200);
        for (i = 0; i < D_00246900; i++) {
            if (D_002468C0[i] != 0) {
                func_001A3FE0(D_002468C0[i], i + 4);
            }
        }
        break;
    case 0x4210:
        func_0019FA00(D_00238858[2], gMenuTextTexList, 1, 0x100);
        func_0019FA00(D_00238858[6], gMenuTextTexList, 3, 0x100);
        func_0019F878(D_00238800[3], gMenuTextTexList, 0xF, 0x80);
        func_0019F878(D_00238800[4], gMenuTextTexList, 0x10, 0x80);
        func_0019F878(D_00238800[5], gMenuTextTexList, 0x11, 0x80);
        func_001A3FE0(D_002468C0[second], 2);
        func_001A4248(D_002468C0[second], 0xE);
        func_001A4FC8(D_002468C0[second], offset / 6, 4, -1);
        func_001A4E50(D_002468C0[second], offset);
        break;
    }
}
