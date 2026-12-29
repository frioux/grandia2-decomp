/* The field program's main, soft reset, shutdown and fatal error. */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0xC];
    u32 held;
    u32 pressed;
} Pad;

extern s32 MenuCardBeepSet(s32);
extern void func_002148B8(s32);
extern Pad *gFieldPad;
extern s32 ScriptFlagTestBit(s32, s32, s32);
extern volatile s32 gFieldVSyncCount;

void FieldSystemShutdown(void);

void FieldSoftReset(void) {
    **(s32 **) 0x104010 = 0;
    MenuCardBeepSet(0);
    njStopDisplay();
    func_00258FB8();
    njReleaseTextureAll();
    (*(s32 (**)(void)) IpPanelUpdateSlot)();
    FieldSystemShutdown();
    syBtExit();
}

void FieldSystemShutdown(void) {
    gdFsFinish();
    syRtcFinish();
    pdExitPeripheral();
    njExitSystem();
    syMallocFinish();
    syHwFinish();
    func_002148B8(0xF);
}

/* the hang screen: prints where the program stopped, forever */
void FieldFatalError(s32 code) {
    for (;;) {
        s32 first;
        s32 second;
        Pad *pad = gFieldPad = (*(Pad * (**)(s32)) pdGetPeripheralSlot)(0);

        if (!(pad->held & 0x606) && (pad->pressed & 8)) {
            FieldSoftReset();
        }
        syMallocStat(&first, &second);
        if (ScriptFlagTestBit(0x19, 6, 1) != 0) {
            (*(void (**)(s32, char *, s32)) njPrintSlot)(0x20014, STR_00244488, first);
            (*(void (**)(s32, char *, s32)) njPrintSlot)(0x20015, STR_002444A0, second);
            (*(void (**)(s32, char *, s32)) njPrintSlot)(0x20018, STR_002444B8, code);
        }
        njWaitVSync();
    }
}

/* Waits a second of frames. */
void FieldWaitSecond(void) {
    s32 end = gFieldVSyncCount;

    end += 0x3C;
    if (gFieldVSyncCount < end) {
        do {
        } while (gFieldVSyncCount < end);
    }
}
