/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct SemaParam {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;
s32 CreateSema(SemaParam *);
void SetAlarm(s32, void (*)(), s32);
void WaitSema(s32);
void DeleteSema(s32);
void _sceCdSleepAlarmHandler();
void _sceCdSleep(u16 arg0) {
    SemaParam param;
    s32 sema;

    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    SetAlarm(arg0, _sceCdSleepAlarmHandler, sema);
    WaitSema(sema);
    DeleteSema(sema);
}
