#include "common.h"

typedef struct {
    u32 unk0;
    void *unk4;
    s32 unk8;
} E;
extern E thTexBuffers[];
extern u32 thTexBufferCount;

E *thTexBufferFind(u32 key) {
    u32 i;

    for (i = 0; i < thTexBufferCount; i++) {
        if (thTexBuffers[i].unk0 == key) {
            return &thTexBuffers[i];
        }
    }
    return 0;
}
