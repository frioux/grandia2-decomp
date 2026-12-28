#include "common.h"

extern void TextFill(s32, s32, s32);
extern s32 D_00236E78;
extern s32 D_00236E7C;
extern s32 ScriptFlagTest(s32);
extern s32 D_002397C8;

void TextClear(void) {
    TextFill(D_00236E78, 0, 0x20000);
    TextFill(D_00236E7C, 0, 0x2000);
}

void TextUpload(s32 arg0) {
    (*(s32 (**)(s32 *))0x100A14)(&D_002397C8);
    (*(s32 (**)(s32, s32, s32, s32))0x1008C8)(arg0, D_00236E78, 0x40000000, 0);
    if (ScriptFlagTest(0x8DF) != 0) {
        (*(s32 (**)())0x1008C8)(arg0 + 2, D_00236E7C, 0x40000000, 0);
        return;
    }
    (*(s32 (**)())0x1008C8)(arg0 + 6, D_00236E7C, 0x40000000, 0);
}
