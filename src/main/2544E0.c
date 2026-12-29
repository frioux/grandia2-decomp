#include "common.h"

extern s32 mcScreenState;
extern s32 sceMcSync(s32, s32 *, void *);
extern s32 mcSaveStep(s32);
extern s32 mcOnSyncResult(s32, s32, s32, s32);

void func_002544E0(void) {
}

s32 mcStat(s32 a) {
    s32 s[2];

    if (mcScreenState != 0) {
        mcSaveStep(a);
        return -1;
    }
    s[0] = 0;
    {
        s32 r = sceMcSync(1, s, (void *)((u32)s | 4));
        s32 y = s[1];

        return mcOnSyncResult(a, r, s[0], y);
    }
}
