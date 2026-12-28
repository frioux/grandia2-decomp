#include "common.h"

extern void func_00254D90(s32);

void func_00251F68(void) {
}

typedef struct {
    u8 pad0[0x38];
    s32 unk38;
    u8 pad3C[0x7C - 0x3C];
} E;
typedef struct {
    s8 unk0;
    s8 unk1;
    u8 pad[0xA];
    s32 index;
} O;
extern E sndBgmChannels[];

void func_00251F70(O *o) {
    if (o != 0) {
        func_00254D90(sndBgmChannels[o->index].unk38);
        o->unk0 = 0;
    }
}
