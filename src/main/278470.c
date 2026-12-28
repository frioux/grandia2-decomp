#include "common.h"

extern s32 viBufCount(s32);
extern void videoDecBeginPut(void *, s32 *, s32 *, s32 *, s32 *);

s32 func_00278470(s32 arg0) {
    return viBufCount(arg0 + 0x48);
}

s32 func_00278490(void *p) {
    s32 a, b, c, d;

    videoDecBeginPut(p, &a, &b, &c, &d);
    return b + d;
}
