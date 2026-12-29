/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
    s32 init_priority;
    s32 attr;
    s32 option;
    s32 pad[2];
} ThreadParam;

extern s32 _sceCdThreadId;
extern ThreadParam _sceCdCbThreadParam;
extern void _sceCdCallbackThread(void);
s32 GetThreadId(void);
s32 StartThread(s32, void *);
s32 ChangeThreadPriority(s32, s32);
extern s32 _sceCdCbThreadId;
extern u8 _sceCdThreadStatus[];
s32 GetThreadId(void);
s32 ReferThreadStatus(s32, void *);
s32 CreateThread(void *);
s32 StartThread(s32, void *);
s32 ChangeThreadPriority(s32, s32);
extern char threadGp[];

s32 sceCdInitEeCB(s32 prio, void *stack, s32 size) {
    s32 ret = 1;
    s32 *p = &_sceCdCbThreadId;

    if (*p == 0) {
        _sceCdThreadId = GetThreadId();
        ReferThreadStatus(_sceCdThreadId, &_sceCdThreadStatus);
        _sceCdCbThreadParam.stackSize = size;
        _sceCdCbThreadParam.gp = &threadGp;
        _sceCdCbThreadParam.entry = _sceCdCallbackThread;
        _sceCdCbThreadParam.stack = stack;
        _sceCdCbThreadParam.priority = prio;
        *p = CreateThread(&_sceCdCbThreadParam);
        StartThread(*p, NULL);
    } else {
        ChangeThreadPriority(*p, prio);
        ret = 0;
    }
    return ret;
}
