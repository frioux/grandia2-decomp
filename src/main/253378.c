#include "common.h"

void func_00253378(void) {
}

typedef struct {
    s32 words[22];
    void *data;
    u32 size;
} Head;

extern void *memcpy(void *, const void *, u32);

/* Lay a save file out in a buffer: the header, then its data. */
u32 mcMakeSaveImage(Head *out, Head *head) {
    *out++ = *head;
    memcpy(out, head->data, head->size);
    return (head->size + 0x25F) >> 9;
}
