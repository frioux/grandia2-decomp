#include "common.h"
#include "slots.h"

typedef struct {
    u16 w;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
} Color;

extern s32 gMcOperation;
extern s32 McGetWork();

s32 SaveFileWrite(s32 arg0, s32 x, s32 y) {
    Color to;
    Color from;

    syRtcGetDate(&from);
    to.w = from.w;
    to.b2 = from.b2;
    to.b3 = from.b3;
    to.b4 = from.b4;
    to.b5 = from.b5;
    to.b6 = from.b6;
    to.b7 = from.b7;
    if (func_00253538(arg0, STR_00244AF8, x, y, &to,
                                                               0x800000FF) != 0) {
        return -1;
    }
    return gMcOperation = 2;
}

s32 McCardSpaceGet(void) {
    volatile unsigned int new_var; /* matching quirk */
    ;
    return (long long) (McGetWork() + 0x14);
}
