#include "common.h"

typedef struct {
    s32 unk0[2];
    s32 *target;
    s32 unkC[2];
    s32 owner;
    u8 pad[0x30];
} E;
extern E dbgMenus[];

s32 dbgMenuIsOpen(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (dbgMenus[i].owner != 0 && (*dbgMenus[i].target & 0x20)) {
            return 1;
        }
    }
    return 0;
}

extern void iSignalSema(s32);
void _sceCdSleepAlarmHandler(s32 a, s32 b, s32 c) {
    iSignalSema(c);
}
