#include "common.h"

extern s32 func_00255860(s32);

void func_00252678(void) {
}

void func_00252680(void) {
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

void func_00252688(O *o) {
    func_00255860(sndBgmChannels[o->index].unk38);
    o->unk1 = 1;
}
