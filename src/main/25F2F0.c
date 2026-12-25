#include "common.h"

void func_0025F2F0(void) {
}

void func_0025F2F8(void) {
}

typedef struct {
    u16 year;
    u8 month, day, hour, minute, second;
} T;

void func_0025F300(T *t, s32 *out) {
    *out = (t->year - 1950) * 31536000 + (t->month - 1) * 2678400 + (t->day - 1) * 86400 + t->hour * 3600 + t->minute * 60 + t->second;
}
