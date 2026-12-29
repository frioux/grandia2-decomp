#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0xC];
    u32 held;
    u32 pressed;
} Pad;

extern Pad *gFieldPad;
extern void FieldSoftReset(void);
extern s32 ScriptFlagTestBit(s32, s32, s32);

/* the hang screen: prints where the program stopped, forever */
void FieldFatalError(s32 code) {
    for (;;) {
        s32 first;
        s32 second;
        Pad *pad = gFieldPad = (*(Pad * (**)(s32)) pdGetPeripheralSlot)(0);

        if (!(pad->held & 0x606) && (pad->pressed & 8)) {
            FieldSoftReset();
        }
        func_0025F2C8(&first, &second);
        if (ScriptFlagTestBit(0x19, 6, 1) != 0) {
            (*(void (**)(s32, char *, s32)) njPrintSlot)(0x20014, STR_00244488, first);
            (*(void (**)(s32, char *, s32)) njPrintSlot)(0x20015, STR_002444A0, second);
            (*(void (**)(s32, char *, s32)) njPrintSlot)(0x20018, STR_002444B8, code);
        }
        njWaitVSync();
    }
}
