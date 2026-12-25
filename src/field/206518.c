#include "common.h"

extern s32 D_002395C4;
extern void func_00204E70(u8, char *);
extern void func_00204490(s32, char *);

void func_00206518(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];

    func_00204E70(file, name);
    func_00204490(port, name);
    D_002395C4 = 4;
}

extern s32 D_002395B8;
extern s32 func_00204378(s32, char *, s32);

s32 func_00206568(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];
    s32 result;

    func_00204E70(file, name);
    result = (*(s32 (**)(s32, char *)) 0x100244)(port, name);
    if (result <= 0) {
        return result;
    }
    result = func_00204378(port, name, D_002395B8);
    if (result != 0) {
        return result;
    }
    D_002395C4 = 3;
    return 0;
}

typedef struct {
    u8 pad0[0x58];
    s32 size;
} Info;

extern s32 D_0023A38C;

s32 func_002065E8(void) {
    Info info;
    s32 result = (*(s32 (**)(Info *, s32)) 0x100200)(&info, D_002395B8);

    if (result == 0) {
        D_0023A38C = info.size;
        return 0;
    }
    return result;
}
