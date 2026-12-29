#include "common.h"

s32 syRtcBcdToInt(u8 bcd) {
    return (bcd >> 4) * 10 + (bcd & 0xF);
}

typedef struct  {
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 unk7;
    u8 unk8;
} T;
extern u8 syRtcClock[];
extern void syRtcReadClock(void);
extern s32 syRtcBcdToInt(u8);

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
