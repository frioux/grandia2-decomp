#include "common.h"
#include "field_debug.h"
#include "slots.h"

extern void func_001780D8();
extern s32 D_00236400;
extern void *D_00239834;
extern s32 D_0023BD00;

void DebugTestModePage(void) {
    s32 temp_v0;

    (*(s32 (**)(s32, s32 *, s32))njPrintSlot)(0x10002, &D_0023BD00, D_00236400);
    if ((*(s32 *)((u8 *)(D_00239834) + 8)) & 0x200) {
        if ((*(s32 *)((u8 *)(D_00239834) + 0x10)) & 0x10000) {
            temp_v0 = D_00236400 + 1;
            D_00236400 = temp_v0;
            if (temp_v0 >= 4) {
                D_00236400 = 0;
            }
        }
    }
    if (D_00236400 == 0) {
        func_001780D8();
    }
}

extern s32 D_00239508;
extern s32 D_00239594;
extern s32 D_00239500;
extern s32 D_0023958C;
extern s32 gFieldCache;
extern void func_00229AF8(s32, s32, s32);

void func_001780D8(void) {
    njPrint(0x20014, STR_0023BD10, D_00239508);
    njPrint(0x190014, STR_0023BD20, D_00239594);
    njPrint(0x20015, STR_0023BD30, D_00239500);
    njPrint(0x190015, STR_0023BD40, D_0023958C);
    njPrint(0x20016, STR_0023BD50, gFieldCache);
    if ((gFieldPad->held & 0x400) && (gFieldPad->pressed & 2)) {
        func_00229AF8(5, 0, 0);
    }
}
