#include "common.h"
#include "battle.h"

typedef struct {
    s32 *data;
    s32 count;
} Unk170418;

extern s32 D_00170400;
extern s32 D_00170408[];
extern Unk170418 D_00170418;

void func_00142C80(void) {
    u8 buffer[0x30];
    s32 *table;

    D_00170400 = 0;
    table = mAlloc(0x4000);
    table[0] = 0;
    (*(void (**)(void *, s32 *, s32, s32, s32))0x100A18)(buffer, table, 0x8902, 0x100, 0x20);
    D_00170418.data = D_00170408;
    D_00170418.count = 1;
    (*(void (**)(void *, void *, s32, s32))0x100A20)(D_00170418.data, buffer, 0xFD, 0x40800000);
    (*(void (**)(void *))0x10077C)(&D_00170418);
    (*(void (**)(void *))0x101798)(table);
}
