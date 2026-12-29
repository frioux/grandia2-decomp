#include "common.h"
#include "slots.h"

typedef struct {
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 unk7;
    u8 unk8;
} RtcDate;

extern void FieldVSyncInstall(void);
extern void FieldGdFsDirsLoad(void);
extern void FieldNinjaInit(void);
extern void FieldDrawInit(void);
extern void FieldCommonTexLoad(void);
extern void FieldSetState(s32);
extern void TexSystemInit(s32);
extern s32 D_00239370;
extern s32 gFieldTextureBuffer;
extern s8 gDebugPrintSize;

/* the field's start: sets everything up and enters state 0 */
void FieldSystemInit(void) {
    RtcDate date;
    s32 seed;

    D_00239370 = 1;
    FieldNinjaInit();
    FieldVSyncInstall();
    (*(void (**)(RtcDate *)) syRtcGetDateSlot)(&date);
    seed = date.year + date.month + date.day + date.hour + date.minute + date.second + date.unk7 +
           date.unk8;
    (*(void (**)(s32)) func_0029BA28_2Slot)(seed);
    (*(void (**)(s32)) func_0029BA28_2Slot)(seed);
    FieldDrawInit();
    FieldSetState(0);
    TexSystemInit(gFieldTextureBuffer);
    njInitPrint(0, 0, 0);
    njPrintSize(gDebugPrintSize);
    FieldGdFsDirsLoad();
    FieldCommonTexLoad();
}
