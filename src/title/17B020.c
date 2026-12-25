#include "common.h"

extern s32 D_00187B38;
extern void func_0017AA10(u8, char *);
extern void func_00204490(s32, char *);
extern s32 D_00187B2C;
extern s32 func_00179FC0(s32, char *, s32);

s32 func_0017B020(s32 port, s32 file) {
    u8 unused[0x60];
    char name[0x20];
    s32 result;

    func_0017AA10(file, name);
    result = (*(s32 (**)(s32, char *)) 0x100244)(port, name);
    if (result <= 0) {
        return result;
    }
    result = func_00179FC0(port, name, D_00187B2C);
    if (result != 0) {
        return result;
    }
    D_00187B38 = 3;
    return 0;
}

typedef struct {
    u8 pad0[0x58];
    s32 size;
} Info;

extern s32 D_0023A38C;
