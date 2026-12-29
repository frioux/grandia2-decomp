#include "common.h"

extern void iSignalSema(s32);
void _sceCdSleepAlarmHandler(s32 a, s32 b, s32 c) {
    iSignalSema(c);
}
