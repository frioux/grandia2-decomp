#include "common.h"

typedef struct ThreadParam {
    s32 status;
    void *entry;
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
    s32 waitType;
    s32 waitId;
    s32 wakeupCount;
} ThreadParam;

typedef struct SemaParam {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;

typedef struct {
    s32 unk0;
    s32 count;
} TtyQueue;
extern s32 D_003FA730;
extern s32 D_01149570;
extern TtyQueue D_01149578;
extern u8 D_01149170[];
extern u8 D_004096F0[];
void func_002A5820(void *);
s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 CreateThread(ThreadParam *);
s32 StartThread(s32, void *);
s32 GetThreadId(void);
s32 ChangeThreadPriority(s32, s32);
s32 func_002A58F8(void) {
    ThreadParam tp;
    SemaParam sp;

    if (D_003FA730 > 0) {
        return -1;
    }
    sp.initCount = 0;
    sp.maxCount = 0xFF;
    D_01149570 = CreateSema(&sp);
    if (D_01149570 < 0) {
        return -1;
    }
    tp.entry = func_002A5820;
    tp.stack = D_01149170;
    tp.stackSize = 0x400;
    tp.gpReg = D_004096F0;
    tp.initPriority = 0;
    D_003FA730 = CreateThread(&tp);
    if (D_003FA730 < 0) {
        DeleteSema(D_01149570);
        return -1;
    }
    D_01149578.unk0 = 0;
    D_01149578.count = 0;
    StartThread(D_003FA730, &D_01149578);
    ChangeThreadPriority(GetThreadId(), 1);
    return D_003FA730;
}
