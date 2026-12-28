#include "common.h"

typedef struct {
    s32 unk0[2];
    s32 *target;
    s32 unkC[2];
    s32 owner;
    u8 pad[0x30];
} E;
extern E D_01144090[];

s32 func_002945C0(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (D_01144090[i].owner != 0 && (*D_01144090[i].target & 0x20)) {
            return 1;
        }
    }
    return 0;
}

extern void iSignalSema(s32);
void _sceCdSleepAlarmHandler(s32 a, s32 b, s32 c) {
    iSignalSema(c);
}
