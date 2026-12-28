#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x74];
} Unk401E20;

extern Unk401E20 sndBgmChannels[];

s32 func_00251FF0(s32 index) {
    return sndBgmChannels[index].unk4;
}
