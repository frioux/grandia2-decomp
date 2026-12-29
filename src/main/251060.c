#include "common.h"

extern void padRepeatSet(s32, s32);
extern s32 D_002AF4BC;
extern s32 vmsLcdFrame;
extern u32 D_002E4F38;
extern u32 padRepeatLast;
extern s32 padRepeatDelay;
extern s32 padRepeatInterval;
extern s32 padRepeatTimer;
extern s32 D_002E4F34;

void padRepeatInit(void) {
    s32 var_v0;
    D_002AF4BC = 0;
    vmsLcdFrame = 0;
    D_002E4F38 = 0xFFFFFFFF;
    padRepeatSet(0xF, 6);
    var_v0 = 7;
    do {
        var_v0 -= 1;
    }
    while (var_v0 >= 0);
}

void padRepeatSet(s32 arg0, s32 arg1) {
    padRepeatLast = 0xFFFFFFFF;
    padRepeatDelay = arg0;
    padRepeatInterval = arg1;
    padRepeatTimer = arg0;
    D_002E4F34 = 0;
}
