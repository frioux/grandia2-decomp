/* score 465, 17 rows differ: 140 bytes against the disc's 132. */
#include "common.h"

typedef struct {
    u32 id;
    u32 unk4;
    u8 pad[0x2C];
    s32 unk34;
    u8 pad2[8];
    s16 unk40;
    u8 pad3[2];
} E;
extern E *D_002E6D1C;
extern u32 D_002E6D20;
extern char D_003FC630[];
extern void func_002A6A80(const char *, E *, s32);

void func_002595D8(E *items, u32 count) {
    u32 i;

    D_002E6D1C = items;
    D_002E6D20 = count;
    if (count >= 0x201) {
        func_002A6A80(D_003FC630, items, 0x200);
    }
    for (i = 0; i < count; i++) {
        D_002E6D1C[i].id = -1;
        D_002E6D1C[i].unk4 = -1;
        D_002E6D1C[i].unk34 = 0;
        D_002E6D1C[i].unk40 = 0;
    }
}

