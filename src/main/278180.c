#include "common.h"

void readBufDelete(void) {
}

typedef struct {
    u8 data[0x180000];
    s32 read;
    s32 write;
    s32 size;
} Ring;

s32 readBufBeginPut(Ring *ring, u8 **out) {
    s32 space = ring->size - ring->write;

    if (space != 0) {
        *out = (u8 *)ring + ring->read;
    }
    return space;
}

void readBufEndPut(Ring *ring, s32 n) {
    s32 size = ring->size;
    s32 write = ring->write;
    s32 space = size - write;
    s32 take = n < space ? n : space;

    ring->read = (ring->read + take) % size;
    ring->write = write + take;
}
