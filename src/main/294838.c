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

extern s32 D_011464C0;
extern ThreadParam D_011464F8;
extern void _sceCdCallbackThread(void);
s32 GetThreadId(void);
s32 StartThread(s32, void *);
s32 ChangeThreadPriority(s32, s32);
extern s32 D_003F9F4C;
extern u8 D_011464C8[];
s32 GetThreadId(void);
s32 ReferThreadStatus(s32, void *);
s32 CreateThread(void *);
s32 StartThread(s32, void *);
s32 ChangeThreadPriority(s32, s32);
extern char D_004096F0[];

s32 sceCdInitEeCB(s32 prio, void *stack, s32 size) {
    s32 ret = 1;
    s32 *p = &D_003F9F4C;

    if (*p == 0) {
        D_011464C0 = GetThreadId();
        ReferThreadStatus(D_011464C0, &D_011464C8);
        D_011464F8.stackSize = size;
        D_011464F8.gp = &D_004096F0;
        D_011464F8.entry = _sceCdCallbackThread;
        D_011464F8.stack = stack;
        D_011464F8.priority = prio;
        *p = CreateThread(&D_011464F8);
        StartThread(*p, NULL);
    } else {
        ChangeThreadPriority(*p, prio);
        ret = 0;
    }
    return ret;
}
