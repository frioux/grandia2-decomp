/* The clock (syRtc). */
#include "common.h"

typedef struct {
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 unk7;
    u8 unk8;
    u8 unk9[0x1];
} T;

extern volatile u8 *iopGetStatus58(void);
extern u8 syRtcClockSecond, syRtcClockMinute, syRtcClockHour, syRtcClockDay, syRtcClockMonth, syRtcClockYear;
extern u8 syRtcClock[];

void func_0025F2F0(void) {
}

void func_0025F2F8(void) {
}

void syRtcDateToCount(T *t, s32 *out) {
    *out = (t->year - 1950) * 31536000 + (t->month - 1) * 2678400 + (t->day - 1) * 86400 + t->hour * 3600 + t->minute * 60 + t->second;
}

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

void syRtcFinish(void) {
}

s32 syRtcBcdToInt(u8 bcd) {
    return (bcd >> 4) * 10 + (bcd & 0xF);
}

s32 syRtcGetDate(T *t) {
    syRtcReadClock();
    t->year = syRtcBcdToInt(syRtcClock[7]);
    t->month = syRtcBcdToInt(syRtcClock[6]);
    t->day = syRtcBcdToInt(syRtcClock[5]);
    t->hour = syRtcBcdToInt(syRtcClock[3]);
    t->minute = syRtcBcdToInt(syRtcClock[2]);
    t->second = syRtcBcdToInt(syRtcClock[1]);
    t->unk7 = 0;
    t->unk8 = 0;
    return 0;
}
