/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 SifGetReg(s32);
extern void SifSetReg(s32, s32);
extern void func_002A4ED0();

s32 sceSifSyncIop(void) {
    if (SifGetReg(4) & 0x40000) {
        SifSetReg(4, 0x40000);
        func_002A4ED0();
        return 1;
    }
    return 0;
}
