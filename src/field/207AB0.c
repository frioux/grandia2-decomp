#include "common.h"
#include "slots.h"

extern s32 gFieldAfsReadHandle;
extern s32 gFieldAfsReadBuffer;
extern s32 gFieldAfsReadSectors;
extern s32 func_001793F8(void);
extern void func_00178CC0(void);

void FieldAfsReadStart(s32 a, s32 b, s32 c) {
    gFieldAfsReadHandle = a;
    gFieldAfsReadSectors = b;
    gFieldAfsReadBuffer = c;
    (*(s32 (**)(s32, s32, s32))afsReadSlot)(gFieldAfsReadHandle, gFieldAfsReadSectors, gFieldAfsReadBuffer);
}

extern s32 gFieldAfsErrorCount;
extern void FieldSoftReset(void);
extern s32 FieldWaitSecond(void);
extern s32 FieldSoftResetRequested(void);

/* the state of a disc read, restarting it on an error */
s32 FieldAfsGetState(s32 file) {
    s32 state;

    if (gFieldAfsErrorCount >= 0x15) {
        sysDiscErrorStub(1, file);
    }
    state = (*(s32 (**)(s32)) afsGetStateSlot)(file);
    if (FieldSoftResetRequested() == 1) {
        FieldSoftReset();
    }
    if (state == 1 || state == 4) {
        FieldWaitSecond();
        gFieldAfsErrorCount++;
        (*(void (**)(s32, s32, s32)) afsReadSlot)(file, gFieldAfsReadSectors, gFieldAfsReadBuffer);
        return 2;
    }
    gFieldAfsErrorCount = 0;
    return state;
}
