#include "common.h"

typedef struct  {
    u32 unk0;
    void *unk4;
    s32 unk8;
} E;
extern E thTexBuffers[];
extern u32 thTexBufferCount;
extern s32 memFree(void *);

void thTexBufferFreeAll(void) {
    u32 i;
    for (i = 0; i < thTexBufferCount; i++) {
        memFree(thTexBuffers[i].unk4);
    }
}
