#include "common.h"

typedef struct {
    s32 type;
    u8 pad[0x68];
} E;
extern E thDrawEntries[];
extern s32 thDrawEntryCount;
extern E *thOpaqueEntries[];
extern s32 thOpaqueEntryCount;
extern char D_003FDBB0[];
extern char D_003FDBE0[];
extern void scePrintf(char *, ...);

E *__th_drawentry_opaque(void) {
    E *e;

    if (thDrawEntryCount >= 0x640) {
        scePrintf(D_003FDBB0, thDrawEntryCount);
        return thOpaqueEntries[0];
    }
    if (thOpaqueEntryCount >= 0x4B0) {
        scePrintf(D_003FDBE0, thOpaqueEntryCount);
        return thOpaqueEntries[0x4B0 - 1];
    }
    e = &thDrawEntries[thDrawEntryCount++];
    thOpaqueEntries[thOpaqueEntryCount++] = e;
    e->type = 1;
    return e;
}
