#include "common.h"

extern s32 thTexWidth(void *);
extern s32 thTexHeight(void *);
extern s32 thTexPixelBytes(s32, s32);

s32 thTexByteSize(s32 arg0) {
    s32 temp_s1;
    void *temp_s0;
    temp_s0 = arg0 + 0x18;
    temp_s1 = thTexWidth(temp_s0);
    return thTexPixelBytes(temp_s1 * thTexHeight(temp_s0), *((s32 *) (((u8 *) temp_s0) + 4)));
}

s32 thTexRowsByteSize(s32 arg0, s32 arg1) {
    void *temp_s1;
    temp_s1 = arg0 + 0x18;
    return thTexPixelBytes(thTexWidth(temp_s1) * arg1, *((s32 *) (((u8 *) temp_s1) + 4)));
}

typedef struct {
    s32 key;
    void *data;
    s32 size;
} TexSlot;

extern void memFree(void *);
extern void *memAlloc(s32);
extern s32 thTexBufferFindIndex(s32);
extern void *memcpy(void *, const void *, s32);
extern void scePrintf(const char *, ...);
extern u32 thTexBufferCount;
extern TexSlot thTexBuffers[];
extern char D_003FE428[];

void thBitBlt_Entry(s32 *tex, void *pixels) {
    s32 alloc = 1;
    s32 slot;
    s32 size;

    slot = thTexBufferFindIndex(*tex);
    size = thTexByteSize((s32) tex);
    if (slot != -1) {
        if (thTexBuffers[slot].size < size) {
            memFree(thTexBuffers[slot].data);
        } else {
            alloc = 0;
        }
    } else {
        if (thTexBufferCount < 0x14F) {
            slot = thTexBufferCount++;
        } else {
            scePrintf(D_003FE428, thTexBufferCount + 1);
            thTexBufferCount++;
            return;
        }
    }
    thTexBuffers[slot].key = *tex;
    thTexBuffers[slot].size = size;
    if (alloc) {
        thTexBuffers[slot].data = memAlloc(size);
    }
    memcpy(thTexBuffers[slot].data, pixels, size);
}

typedef struct {
    u32 key;
    void *data;
    s32 flags;
} Entry;

/* keep: D_00DBBEA0 */ /* the texture buffers, seen as another type */
extern Entry D_00DBBEA0[];
extern u32 thTexBufferCount;
extern void memFree(void *);

/* Release an entry and move the last one into its place. */
void thTexBufferRemove(u32 index) {
    u32 last;

    if (index < thTexBufferCount) {
        D_00DBBEA0[index].key = 0xFFFFFFFF;
        memFree(D_00DBBEA0[index].data);
        D_00DBBEA0[index].data = 0;
        D_00DBBEA0[index].flags = 0;
        last = thTexBufferCount - 1;
        if (index < last) {
            D_00DBBEA0[index].key = D_00DBBEA0[last].key;
            D_00DBBEA0[index].data = D_00DBBEA0[last].data;
            D_00DBBEA0[last].data = 0;
            D_00DBBEA0[index].flags = D_00DBBEA0[last].flags;
            D_00DBBEA0[last].key = 0xFFFFFFFF;
            D_00DBBEA0[last].flags = 0;
        }
        thTexBufferCount = last;
    }
}

typedef struct  {
    u32 gbix;
    u8 pad4[0x30];
    s32 unk34;
    u8 pad38[0xC];
} Slot;
extern Slot *njTexMemList;
extern u32 njTexMemCount;
extern u32 thTexAutoGbix;
extern char D_003FE458[];
extern void scePrintf(const char *, ...);

Slot *thTexMemListGet(u32 gbix) {
    u32 i;
    Slot *s;
    u32 key;
    s = njTexMemList;
    if (s == 0) {
        return 0;
    }
    for (i = 0; i < njTexMemCount; i++, s++) {
        if (s->gbix == gbix) {
            if (gbix == -1) {
                s->gbix = thTexAutoGbix--;
                s->unk34 = 0;
            }
            return s;
        }
    }
    for (i = 0, s = njTexMemList; i < njTexMemCount; i++, s++) {
        if (s->gbix == -1) {
            s->gbix = gbix;
            s->unk34 = 0;
            return s;
        }
    }
    scePrintf(D_003FE458, gbix);
    return 0;
}
