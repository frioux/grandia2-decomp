#include "common.h"

typedef struct {
    u8 pad0[0xC];
} Entry;

typedef struct {
    void *entries;
    s32 count;
} Menu;

extern s32 D_00236E78; /* texture of the menu parts */
extern u8 *D_00236E84; /* 0x2C bytes a part */
extern Menu D_002397E0;
extern Entry D_00239D80[];
extern s32 D_00238768[];

void func_001A08A8(s32 texture, s32 value, s32 size);
void func_001A2048(Menu *menu);
void func_0019FA00(s32 text, Menu *window, s32 line, s32 flags);
void func_001B89F8(s32 arg);

void func_001A2F70(void) {
    func_001A08A8(D_00236E78, 0, 0x20000);
    (*(void (**)(void *, s32, s32, s32, s32))0x100A18)(D_00236E84, D_00236E78, 0x8902, 0x200, 0x20);
    (*(void (**)(Entry *, void *, s32, s32))0x100A20)(&D_00239D80[0], D_00236E84, 0x89180000, 0x40800000);
    (*(void (**)(void *, s32, s32, s32, s32))0x100A18)(D_00236E84 + 0x58, D_00236E78, 0x8902, 0x100, 0x20);
    (*(void (**)(Entry *, void *, s32, s32))0x100A20)(&D_00239D80[2], D_00236E84 + 0x58, 0x89180002, 0x40800000);
    (*(void (**)(void *, s32, s32, s32, s32))0x100A18)(D_00236E84 + 0x84, D_00236E78, 0x8902, 0x100, 0x20);
    (*(void (**)(Entry *, void *, s32, s32))0x100A20)(&D_00239D80[3], D_00236E84 + 0x84, 0x89180003, 0x40800000);
    (*(void (**)(void *, s32, s32, s32, s32))0x100A18)(D_00236E84 + 0x2c, D_00236E78, 0x8902, 0x80, 0x20);
    (*(void (**)(Entry *, void *, s32, s32))0x100A20)(&D_00239D80[1], D_00236E84 + 0x2c, 0x89180001, 0x40800000);
    D_002397E0.entries = D_00239D80;
    D_002397E0.count = 4;
    func_001A2048(&D_002397E0);
    func_0019FA00(D_00238768[0], &D_002397E0, 1, 0x80);
    func_0019FA00(D_00238768[1], &D_002397E0, 2, 0x100);
    func_0019FA00(D_00238768[2], &D_002397E0, 3, 0x100);
    func_001B89F8(0);
}
