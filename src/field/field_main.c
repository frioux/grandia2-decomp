/* The field program's main, soft reset, shutdown and fatal error. */
#include "common.h"
#include "slots.h"
#include "field_pad.h"
#include "sys_vars.h"

extern s32 MenuCardBeepSet(s32);
extern void FieldShutdownStub(s32);
extern s32 ScriptFlagTestBit(s32, s32, s32);
extern volatile s32 gFieldVSyncCount;

void FieldSystemShutdown(void);

extern void FieldSystemInit(void);
extern s32 FieldShutdown(void);
extern s32 FieldFrameTick(void);
extern void FieldGccMain(void);
extern s32 gFieldSystemInitDone;
extern s8 gFieldExit;
extern s8 gFixed30Fps;
extern s32 gPerfFrameTicks;
extern s8 gFieldNextProgram;
extern s32 gFieldArgData;
extern s32 gFieldProgramArg;
extern char gFieldMainEnterFormat[];
extern char gFieldMainExitFormat[];

/* The field's main function, which its entry jumps to: a frame until the tick
   or a flag says to leave, then the number of the program to run next. */
s32 FieldMain(s32 programArg, s32 argData) {
    s32 start;

    FieldGccMain();
    (*(void (**)(char *)) scePrintfSlot)(gFieldMainEnterFormat);
    gFieldProgramArg = programArg;
    gFieldArgData = argData;
    gFieldSystemInitDone = 0;
    FieldSystemInit();
    gFieldSystemInitDone = 1;
    for (;;) {
        gFieldVSyncCount = 0;
        start = syTmrGetCount();
        gFieldPad = (*(s32 (**)(s32)) padGetPeripheralSlot)(1);
        if (FieldFrameTick() < 0) {
            break;
        }
        gPerfFrameTicks = syTmrDiffCount(start, syTmrGetCount());
        if (gFieldExit == 1) {
            break;
        }
        if (gFixed30Fps == 1) {
            while (gFieldVSyncCount == 0) {
                /* matching quirk: emits nothing; keeps the address in the register the disc has */
                if (gFieldExit) {
                }
            }
        }
        vmsLcdUpdateBoot();
        njWaitVSync();
    }
    njSetVSyncFunction(0);
    FieldShutdown();
    vmsLcdFrame = 0;
    MenuCardBeepSet(0);
    (*(void (**)(char *, s32)) scePrintfSlot)(gFieldMainExitFormat, gFieldNextProgram | 0x10000);
    return gFieldNextProgram | 0x10000;
}

void FieldSoftReset(void) {
    vmsLcdFrame = 0;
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
    FieldShutdownStub(0xF);
}

/* the hang screen: prints where the program stopped, forever */
void FieldFatalError(s32 code) {
    for (;;) {
        s32 first;
        s32 second;
        FieldPad *pad = gFieldPad = (*(FieldPad * (**)(s32)) pdGetPeripheralSlot)(0);

        if (!(pad->off & (PAD_X | PAD_Y | PAD_A | PAD_B)) && (pad->pressed & PAD_START)) {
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
