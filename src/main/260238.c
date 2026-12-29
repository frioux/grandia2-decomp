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
extern volatile s32 gsVblankCount, gsVblankSinceSwap, gsDisplayField;
extern s32 gsSwapThreadId;
extern s32 gsFrameCount;
extern volatile s32 gsSwapBothFields;
extern u8 gsSwapThreadStack[];
extern u8 threadGp[];
extern void gsInitDisplay(void), gsSwapThread(void);
extern s32 vifPacketBegin(void);
extern s32 CreateThread(ThreadParam *);
extern void StartThread(s32, s32);
extern void vifAddCntTag(void);
extern s32 printf(const char *, ...);
extern char D_003FD5F8[];
extern void D_0025FB68(void);
extern void AddIntcHandler(s32, void (*)(void), s32);
extern void EnableIntc(s32);

void gsSwapThreadInit(void) {
    ThreadParam p;
    s32 id;

    gsVblankCount = 0;
    gsVblankSinceSwap = 0;
    gsDisplayField = 0;
    gsFrameCount = 0;
    gsSwapBothFields = 0;
    gsInitDisplay();
    p.entry = gsSwapThread;
    p.stack = gsSwapThreadStack;
    p.stackSize = 0x800;
    p.priority = 1;
    p.gp = threadGp;
    p.option = 0;
    id = CreateThread(&p);
    gsSwapThreadId = id;
    StartThread(id, 0);
    if (vifPacketBegin() == -1) {
        printf(D_003FD5F8);
        for (;;) {
        }
    }
    vifAddCntTag();
    AddIntcHandler(2, D_0025FB68, 0);
    EnableIntc(2);
}
