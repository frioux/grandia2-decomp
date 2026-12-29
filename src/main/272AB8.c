#include "common.h"

typedef struct {
    u32 unk0;
    void *unk4;
    s32 unk8;
} E;
extern E thTexBuffers[];
extern u32 thTexBufferCount;

s32 thTexBufferFindIndex(u32 key) {
    u32 i;

    for (i = 0; i < thTexBufferCount; i++) {
        if (thTexBuffers[i].unk0 == key) {
            return i;
        }
    }
    return -1;
}
