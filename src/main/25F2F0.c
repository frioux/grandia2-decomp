#include "common.h"

void func_0025F2F0(void) {
}

void func_0025F2F8(void) {
}

typedef struct {
    u16 year;
    u8 month, day, hour, minute, second;
} T;

void syRtcDateToCount(T *t, s32 *out) {
    *out = (t->year - 1950) * 31536000 + (t->month - 1) * 2678400 + (t->day - 1) * 86400 + t->hour * 3600 + t->minute * 60 + t->second;
}

extern volatile u8 *iopGetStatus58(void);
extern u8 syRtcClockSecond, syRtcClockMinute, syRtcClockHour, syRtcClockDay, syRtcClockMonth, syRtcClockYear;

void syRtcReadClock(void) {
    volatile u8 *clock = iopGetStatus58();

    if (clock[7] >= 0 && clock[7] < 0x9A) {
        syRtcClockYear = clock[7];
    }
    if ((u8)(clock[6] - 1) < 0x12) {
        syRtcClockMonth = clock[6];
    }
    if ((u8)(clock[5] - 1) < 0x31) {
        syRtcClockDay = clock[5];
    }
    if (clock[3] >= 0 && clock[3] < 0x24) {
        syRtcClockHour = clock[3];
    }
    if (clock[2] >= 0 && clock[2] < 0x5A) {
        syRtcClockMinute = clock[2];
    }
    if (clock[1] >= 0 && clock[1] < 0x5A) {
        syRtcClockSecond = clock[1];
    }
}
