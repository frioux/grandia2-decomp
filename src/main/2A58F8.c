/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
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
extern s32 _sceKernelHelperThreadId;
extern s32 _sceKernelHelperSema;
extern TtyQueue _sceKernelHelperQueue;
extern u8 _sceKernelHelperStack[];
extern u8 D_004096F0[];
void topThread(void *);
s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 CreateThread(ThreadParam *);
s32 StartThread(s32, void *);
s32 GetThreadId(void);
s32 ChangeThreadPriority(s32, s32);
s32 InitThread(void) {
    ThreadParam tp;
    SemaParam sp;

    if (_sceKernelHelperThreadId > 0) {
        return -1;
    }
    sp.initCount = 0;
    sp.maxCount = 0xFF;
    _sceKernelHelperSema = CreateSema(&sp);
    if (_sceKernelHelperSema < 0) {
        return -1;
    }
    tp.entry = topThread;
    tp.stack = _sceKernelHelperStack;
    tp.stackSize = 0x400;
    tp.gpReg = D_004096F0;
    tp.initPriority = 0;
    _sceKernelHelperThreadId = CreateThread(&tp);
    if (_sceKernelHelperThreadId < 0) {
        DeleteSema(_sceKernelHelperSema);
        return -1;
    }
    _sceKernelHelperQueue.unk0 = 0;
    _sceKernelHelperQueue.count = 0;
    StartThread(_sceKernelHelperThreadId, &_sceKernelHelperQueue);
    ChangeThreadPriority(GetThreadId(), 1);
    return _sceKernelHelperThreadId;
}
