#include "common.h"

extern void func_0017AAD8(s32 size, s32 b);

void func_0017AF78(s32 kind) {
    switch (kind) {
    case 1:
        func_0017AAD8(0x6000, 0);
        break;
    case 2:
        func_0017AAD8(0x7000, 0);
        break;
    case 3:
        func_0017AAD8(0x9000, 0);
        break;
    }
}

extern s32 D_00187B38;
extern void func_0017AA10(s32 i, void *out);
extern void func_0017A0D8(s32 a, void *b);

void func_0017AFD0(s32 arg0, s32 arg1) {
    u8 unused[0x60];
    u8 buffer[0x20];

    func_0017AA10(arg1 & 0xFF, buffer);
    func_0017A0D8(arg0, buffer);
    D_00187B38 = 4;
}
