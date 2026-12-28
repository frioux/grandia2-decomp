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
void func_002A5688(s32, void (*)(), s32);
void WaitSema(s32);
void DeleteSema(s32);
void func_00294610();
void func_00294618(u16 arg0) {
    SemaParam param;
    s32 sema;

    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    func_002A5688(arg0, func_00294610, sema);
    WaitSema(sema);
    DeleteSema(sema);
}
