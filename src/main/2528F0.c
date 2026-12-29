#include "common.h"

s32 mcPortOfDrive(s32 value) {
    switch (value) {
    case 0:
        return 0;
    case 1:
        return 1;
    default:
        return -1;
    }
}

typedef struct {
    u64 d[12];
} __attribute__((packed)) S;

s32 mcAnalyzeSaveImage(S *d, S *s) {
    *d = *s;
    ((u8 **)d)[0x16] = (u8 *)(s + 1);
    return 0;
}
