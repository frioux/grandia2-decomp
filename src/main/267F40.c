#include "common.h"

typedef struct {
    s32 type;
    u8 pad[0x68];
} E;
extern E thDrawEntries[];
extern s32 thDrawEntryCount;
extern E *thModifierEntries[];
extern s32 thModifierEntryCount;
extern char D_003FDC10[];
extern char D_003FDC40[];
extern void scePrintf(char *, ...);

E *__th_drawentry_modifier(void) {
    E *e;

    if (thDrawEntryCount >= 0x640) {
        scePrintf(D_003FDC10, thDrawEntryCount);
        return thModifierEntries[0];
    }
    if (thModifierEntryCount >= 0x12C) {
        scePrintf(D_003FDC40, thModifierEntryCount);
        return thModifierEntries[0x12C - 1];
    }
    e = &thDrawEntries[thDrawEntryCount++];
    thModifierEntries[thModifierEntryCount++] = e;
    e->type = 1;
    return e;
}
