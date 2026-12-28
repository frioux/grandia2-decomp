#include "common.h"

typedef struct {
    u8 pad0[0xC];
} Entry;

typedef struct {
    u8 pad0[0x2C];
} Part;

typedef struct {
    Entry *entries;
    s32 count;
} Menu;

extern s32 D_00236E78; /* texture of the menu parts */
extern Part *D_00236E84;
extern Menu D_002397E0;
extern Entry D_00239D80[];
extern s32 D_00238768[];

void TextFill(s32 texture, s32 value, s32 size);
void func_001A2048(Menu *menu);
void TextDrawSjisProportional(s32 text, Menu *window, s32 line, s32 flags);
void func_001B89F8(s32 arg);

void MenuSetupCommandLabels(void) {
    TextFill(D_00236E78, 0, 0x20000);
    (*(void (**)(void *, s32, s32, s32, s32))0x100A18)(D_00236E84, D_00236E78, 0x8902, 0x200, 0x20);
    (*(void (**)(Entry *, void *, s32, s32))0x100A20)(&D_00239D80[0], D_00236E84, 0x89180000, 0x40800000);
    (*(void (**)(void *, s32, s32, s32, s32))0x100A18)(D_00236E84 + 2, D_00236E78, 0x8902, 0x100, 0x20);
    (*(void (**)(Entry *, void *, s32, s32))0x100A20)(&D_00239D80[2], D_00236E84 + 2, 0x89180002, 0x40800000);
    (*(void (**)(void *, s32, s32, s32, s32))0x100A18)(D_00236E84 + 3, D_00236E78, 0x8902, 0x100, 0x20);
    (*(void (**)(Entry *, void *, s32, s32))0x100A20)(&D_00239D80[3], D_00236E84 + 3, 0x89180003, 0x40800000);
    (*(void (**)(void *, s32, s32, s32, s32))0x100A18)(D_00236E84 + 1, D_00236E78, 0x8902, 0x80, 0x20);
    (*(void (**)(Entry *, void *, s32, s32))0x100A20)(&D_00239D80[1], D_00236E84 + 1, 0x89180001, 0x40800000);
    D_002397E0.entries = D_00239D80;
    D_002397E0.count = 4;
    func_001A2048(&D_002397E0);
    TextDrawSjisProportional(D_00238768[0], &D_002397E0, 1, 0x80);
    TextDrawSjisProportional(D_00238768[1], &D_002397E0, 2, 0x100);
    TextDrawSjisProportional(D_00238768[2], &D_002397E0, 3, 0x100);
    func_001B89F8(0);
}

extern u16 D_002397EC;
extern Menu D_002397D8;
extern Entry D_00239B70[];

#define njSetTexturePath (*(void (**)(void *, s32, s32, s32, s32))0x100A18)
#define njSetTextureName (*(void (**)(Entry *, void *, s32, s32))0x100A20)

void func_001A1E50(s32 a);

void MenuSetupScreenLabels(void) {
    s32 i;

    TextFill(D_00236E78, 0, 0x20000);
    func_001A1E50(0x81);
    D_002397D8.entries = D_00239B70;
    switch (D_002397EC) {
    case 0xFFFF:
        {
        for (i = 0; i < 8; i++) {
            njSetTexturePath(&D_00236E84[i], D_00236E78, 0x8902, 0x100, 0x20);
            njSetTextureName(&D_00239B70[i], &D_00236E84[i], 0x89100000 + i, 0x40800000);
        }
        }
        D_002397D8.count = 8;
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        {
        for (i = 0; i < 7; i++) {
            njSetTexturePath(&D_00236E84[i + 19], D_00236E78, 0x8902, 0x40, 0x20);
            njSetTextureName(&D_00239B70[i + 19], &D_00236E84[i + 19], 0x89100013 + i, 0x40800000);
        }
        }
        {
        for (i = 0; i < 19; i++) {
            njSetTexturePath(&D_00236E84[i], D_00236E78, 0x8902, 0x100, 0x20);
            njSetTextureName(&D_00239B70[i], &D_00236E84[i], 0x89100000 + i, 0x40800000);
        }
        }
        D_002397D8.count = 26;
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        {
        for (i = 0; i < 9; i++) {
            njSetTexturePath(&D_00236E84[i], D_00236E78, 0x8902, 0x100, 0x20);
            njSetTextureName(&D_00239B70[i], &D_00236E84[i], 0x89100000 + i, 0x40800000);
        }
        }
        {
        for (i = 0; i < 1; i++) {
            njSetTexturePath(&D_00236E84[i + 9], D_00236E78, 0x8902, 0x100, 0x100);
            njSetTextureName(&D_00239B70[i + 9], &D_00236E84[i + 9], 0x89100009 + i, 0x40800000);
        }
        }
        D_002397D8.count = 10;
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        {
        for (i = 0; i < 6; i++) {
            njSetTexturePath(&D_00236E84[i], D_00236E78, 0x8902, 0x40, 0x20);
            njSetTextureName(&D_00239B70[i], &D_00236E84[i], 0x89100000 + i, 0x40800000);
        }
        }
        {
        for (i = 0; i < 16; i++) {
            njSetTexturePath(&D_00236E84[i + 6], D_00236E78, 0x8902, 0x100, 0x20);
            njSetTextureName(&D_00239B70[i + 6], &D_00236E84[i + 6], 0x89100006 + i, 0x40800000);
        }
        }
        D_002397D8.count = 22;
        break;
    case 0x3000:
        {
        for (i = 0; i < 1; i++) {
            njSetTexturePath(&D_00236E84[i], D_00236E78, 0x8902, 0x80, 0x20);
            njSetTextureName(&D_00239B70[i], &D_00236E84[i], 0x89100000 + i, 0x40800000);
        }
        }
        {
        for (i = 0; i < 10; i++) {
            njSetTexturePath(&D_00236E84[i + 1], D_00236E78, 0x8902, 0x40, 0x20);
            njSetTextureName(&D_00239B70[i + 1], &D_00236E84[i + 1], i + 0x89100001, 0x40800000);
        }
        }
        {
        for (i = 0; i < 11; i++) {
            njSetTexturePath(&D_00236E84[i + 11], D_00236E78, 0x8902, 0x100, 0x20);
            njSetTextureName(&D_00239B70[i + 11], &D_00236E84[i + 11], 0x8910000B + i, 0x40800000);
        }
        }
        D_002397D8.count = 22;
        break;
    case 0x4000:
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        {
        for (i = 0; i < 14; i++) {
            njSetTexturePath(&D_00236E84[i], D_00236E78, 0x8902, 0x100, 0x20);
            njSetTextureName(&D_00239B70[i], &D_00236E84[i], 0x89100000 + i, 0x40800000);
        }
        }
        {
        for (i = 0; i < 1; i++) {
            njSetTexturePath(&D_00236E84[i + 14], D_00236E78, 0x8902, 0x200, 0x20);
            njSetTextureName(&D_00239B70[i + 14], &D_00236E84[i + 14], 0x8910000E + i, 0x40800000);
        }
        }
        {
        for (i = 0; i < 3; i++) {
            njSetTexturePath(&D_00236E84[i + 15], D_00236E78, 0x8902, 0x80, 0x20);
            njSetTextureName(&D_00239B70[i + 15], &D_00236E84[i + 15], 0x8910000F + i, 0x40800000);
        }
        }
        D_002397D8.count = 18;
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        {
        for (i = 0; i < 6; i++) {
            njSetTexturePath(&D_00236E84[i + 12], D_00236E78, 0x8902, 0x40, 0x20);
            njSetTextureName(&D_00239B70[i + 12], &D_00236E84[i + 12], 0x8910000C + i, 0x40800000);
        }
        }
        {
        for (i = 0; i < 12; i++) {
            njSetTexturePath(&D_00236E84[i], D_00236E78, 0x8902, 0x100, 0x20);
            njSetTextureName(&D_00239B70[i], &D_00236E84[i], 0x89100000 + i, 0x40800000);
        }
        }
        {
        for (i = 0; i < 3; i++) {
            njSetTexturePath(&D_00236E84[i + 18], D_00236E78, 0x8902, 0x80, 0x20);
            njSetTextureName(&D_00239B70[i + 18], &D_00236E84[i + 18], 0x89100012 + i, 0x40800000);
        }
        }
        D_002397D8.count = 21;
        break;
    case 0x6000:
    case 0x6110:
    case 0x6200:
        {
        for (i = 0; i < 1; i++) {
            njSetTexturePath(&D_00236E84[i], D_00236E78, 0x8902, 0x80, 0x20);
            njSetTextureName(&D_00239B70[i], &D_00236E84[i], 0x89100000 + i, 0x40800000);
        }
        }
        D_002397D8.count = 1;
        break;
    case 0x7000:
        {
        for (i = 0; i < 13; i++) {
            njSetTexturePath(&D_00236E84[i], D_00236E78, 0x8902, 0x100, 0x20);
            njSetTextureName(&D_00239B70[i], &D_00236E84[i], 0x89100000 + i, 0x40800000);
        }
        }
        D_002397D8.count = 13;
        break;
    case 0xE000:
    case 0xE001:
    case 0xE002:
    case 0xE003:
    case 0xE010:
    case 0xE011:
    case 0xE020:
    case 0xE800:
    case 0xE810:
        {
        for (i = 0; i < 8; i++) {
            njSetTexturePath(&D_00236E84[i], D_00236E78, 0x8902, 0x200, 0x20);
            njSetTextureName(&D_00239B70[i], &D_00236E84[i], 0x89100000 + i, 0x40800000);
        }
        }
        {
        for (i = 0; i < 4; i++) {
            njSetTexturePath(&D_00236E84[i + 8], D_00236E78, 0x8902, 0x80, 0x20);
            njSetTextureName(&D_00239B70[i + 8], &D_00236E84[i + 8], 0x89100008 + i, 0x40800000);
        }
        }
        {
        for (i = 0; i < 2; i++) {
            njSetTexturePath(&D_00236E84[i + 12], D_00236E78, 0x8902, 0x40, 0x20);
            njSetTextureName(&D_00239B70[i + 12], &D_00236E84[i + 12], 0x8910000C + i, 0x40800000);
        }
        }
        {
        for (i = 0; i < 2; i++) {
            njSetTexturePath(&D_00236E84[i + 14], D_00236E78, 0x8902, 0x100, 0x20);
            njSetTextureName(&D_00239B70[i + 14], &D_00236E84[i + 14], 0x8910000E + i, 0x40800000);
        }
        }
        D_002397D8.count = 16;
        break;
    }
    do { /* matching quirk */
        func_001A2048(&D_002397D8);
    } while (0);
}
