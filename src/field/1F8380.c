#include "common.h"
#include "slots.h"
#include "field_pad.h"

extern void func_001F8288(void);
extern s32 func_002075C0(s32, s32, s32);

/* the hang screen: prints where the program stopped, forever */
void func_001F8380(s32 code) {
    for (;;) {
        s32 first;
        s32 second;
        FieldPad *pad = gFieldPad = func_0025EAD0(0);

        if (!(pad->down & 0x606) && (pad->pressed & 8)) {
            func_001F8288();
        }
        func_0025F2C8(&first, &second);
        if (func_002075C0(0x19, 6, 1) != 0) {
            (*(void (**)(s32, char *, s32)) njPrintSlot)(0x20014, STR_00244488, first);
            (*(void (**)(s32, char *, s32)) njPrintSlot)(0x20015, STR_002444A0, second);
            (*(void (**)(s32, char *, s32)) njPrintSlot)(0x20018, STR_002444B8, code);
        }
        njWaitVSync();
    }
}
