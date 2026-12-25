#include "common.h"

s32 func_0025F460(u8 bcd) {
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
extern u8 D_0040FAD0[];
extern void func_0025F378(void);
extern s32 func_0025F460(u8);

s32 func_0025F480(T *t) {
    func_0025F378();
    t->year = func_0025F460(D_0040FAD0[7]);
    t->month = func_0025F460(D_0040FAD0[6]);
    t->day = func_0025F460(D_0040FAD0[5]);
    t->hour = func_0025F460(D_0040FAD0[3]);
    t->minute = func_0025F460(D_0040FAD0[2]);
    t->second = func_0025F460(D_0040FAD0[1]);
    t->unk7 = 0;
    t->unk8 = 0;
    return 0;
}
