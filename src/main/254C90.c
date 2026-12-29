#include "common.h"

extern s32 mcPollPort;
typedef struct {
    u8 pad0[0x10];
    s32 unk10;
} Streams;
extern Streams *gdFsWork;

s32 mcNextPollPort(void) {
    if (++mcPollPort >= 2) {
        mcPollPort = 0;
    }
    return mcPollPort;
}

s32 gdFsGetCurrentDir(void) {
    return gdFsWork->unk10 + 0x1A;
}
