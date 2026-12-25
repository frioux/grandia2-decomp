#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x74];
} Unk401E20;

extern Unk401E20 D_401E20[];

s32 func_00251FF0(s32 index) {
    return D_401E20[index].unk4;
}
