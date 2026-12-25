#include "common.h"

extern s32 D_002E71B4;
extern void func_0025FF98();
extern void func_00269700();
extern s32 D_002E6C0C;
extern s32 D_0040B844;

void func_00259598(void) {
}

void func_002595A0(s32 value) {
    D_002E71B4 = value;
}

void func_002595B0(void) {
    D_002E6C0C = 0;
    func_00269700();
    D_0040B844 = 0;
    func_0025FF98();
}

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
extern void func_002A6A80(const char *, u32, s32);

void func_002595D8(E *items, u32 count) {
    u32 i;
    E *p;

    D_002E6D1C = items;
    D_002E6D20 = count;
    if (count > 0x200) {
        func_002A6A80(D_003FC630, count, 0x200);
    }
    for (i = 0; i < count; i++) {
        D_002E6D1C[i].id = -1;
        D_002E6D1C[i].unk4 = -1;
        D_002E6D1C[i].unk34 = 0;
        D_002E6D1C[i].unk40 = 0;
    }
}
