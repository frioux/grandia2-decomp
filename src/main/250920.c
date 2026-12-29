#include "common.h"

typedef struct {
    u8 pad[0x10];
    u32 buttons;
} Pad;
typedef struct {
    s32 a;
    s32 b;
} Pair;
extern char D_003FA920[], D_003FA938[];
extern s32 sysCardSlotStateChanged;
extern Pair sysCardSlotState;
extern s32 printf(const char *, ...);
extern void mcSetCompleteCallback(void *);
extern void sysCardEventCallback(void);
extern void mcInit(s32, s32, s32, s32);
extern s32 sysCardCheckResult(void);
extern void initAlert(void);
extern void njSetBackColor(s32, s32, s32);
extern void func_00250C18(s32);
extern void drawAlert(s32);
extern void exitAlert(void);
extern void njWaitVSync(void);
extern void mcStat(s32);
extern Pad *padGetPeripheral(s32);
extern void mcCheckSync(void);

void checkSaveArea(void) {
    s32 r;
    Pad *pad;

    printf(D_003FA920);
    mcSetCompleteCallback(sysCardEventCallback);
    mcInit(0, 0, 0, 0);
    if (sysCardCheckResult() != 8) {
        initAlert();
        njSetBackColor(0, 0, 0);
        r = sysCardCheckResult();
        func_00250C18(r);
        goto top;
    changed:
        func_00250C18(r);
        printf(D_003FA938, sysCardSlotState.a, sysCardSlotState.b);
        sysCardSlotStateChanged = 0;
    frame:
        drawAlert(r);
        if (pad->buttons & 4) {
            goto quit;
        }
        if (pad->buttons & 8) {
            goto quit;
        }
        {
            njWaitVSync();
        top:
            mcStat(0);
            pad = padGetPeripheral(0);
            if (sysCardSlotStateChanged == 0) {
                goto frame;
            }
            r = sysCardCheckResult();
            if (r != 8) {
                goto changed;
            }
        }
    quit:
        exitAlert();
    }
    mcSetCompleteCallback(0);
    mcCheckSync();
}
