#include "common.h"

typedef struct MovTimeStamp {
    s64 pts;
    s64 dts;
    s32 pos;
    s32 len;
} MovTimeStamp;

typedef struct MovDmaTag {
    u64 tag;
    u64 pad;
} MovDmaTag;

typedef struct ViBuf {
    u8 *data;
    MovDmaTag *tag;
    s32 n;
    s32 dmaStart;
    s32 dmaN;
    s32 readBytes;
    s32 buffSize;
    u32 env[9];
    s32 sema;
    s32 isActive;
    s64 totalBytes;
    MovTimeStamp *ts;
    s32 nTs;
    s32 countTs;
    s32 wtTs;
} ViBuf;
s32 func_002796C8(ViBuf *arg0, s32 arg1) {
    s32 found;
    s32 ret;
    s32 period;
    s32 count;
    s32 i;
    s32 pos;
    MovTimeStamp *e;

    found = 0;
    ret = 0;
    period = arg0->n << 11;
    count = arg0->countTs;
    pos = arg0->wtTs;
    if (count > 0) {
        for (i = 0; i < count && !found; i++) {
            e = &arg0->ts[(pos - count + arg0->nTs + i) % arg0->nTs];
            if ((arg1 + period - e->pos) % period < e->len) {
                found = 1;
                ret = 1;
            }
        }
    }
    return ret;
}
