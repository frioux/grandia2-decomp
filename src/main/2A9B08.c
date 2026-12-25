#include "common.h"

extern s32 SifGetReg(s32);
extern void SifSetReg(s32, s32);
extern void func_002A4ED0();

s32 func_002A9B08(void) {
    if (SifGetReg(4) & 0x40000) {
        SifSetReg(4, 0x40000);
        func_002A4ED0();
        return 1;
    }
    return 0;
}
