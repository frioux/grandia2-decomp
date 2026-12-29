#include "common.h"

extern s32 viBufCount(s32);
extern void videoDecBeginPut(void *, s32 *, s32 *, s32 *, s32 *);

s32 videoDecInputCount(s32 arg0) {
    return viBufCount(arg0 + 0x48);
}

s32 videoDecInputSpaceCount(void *p) {
    s32 a, b, c, d;

    videoDecBeginPut(p, &a, &b, &c, &d);
    return b + d;
}
