#include "common.h"

extern s32 gdFsReqDrvRead(s32);
extern s32 gdFsReqRd32(s32);

typedef struct {
    u8 pad0[0x38];
    s32 stream;
    u8 pad3C[0x7C - 0x3C];
} E;
typedef struct {
    s8 unk0;
    s8 state;
    u8 pad[0xA];
    s32 index;
} O;
extern E gAfsPartitions[];

void afsRead(O *o, s32 arg1, s32 arg2) {
    o->state = 2;
    if (arg2 != 0) {
        gdFsReqRd32(gAfsPartitions[o->index].stream);
        NO_TAIL_CALL();
        return;
    }
    gdFsReqDrvRead(gAfsPartitions[o->index].stream);
    NO_TAIL_CALL();
}
