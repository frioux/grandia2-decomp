#include "common.h"

extern void FlushCache(s32);
extern void SyncDCache(s32, s32);

void syCacheFlushRange(s32 arg0, s32 arg1) {
    FlushCache(0);
    SyncDCache(arg0, arg0 + arg1);
}
