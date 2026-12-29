#include "common.h"

typedef struct {
    u8 pad0[0x32];
    u16 unk32;
} S227AD0_arg0;

void ChrObjSetFlagsGuest(S227AD0_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        arg0->unk32 = (u16) ((arg0->unk32) | arg1);
        return;
    }
    arg0->unk32 = (u16) ((arg0->unk32) & (~arg1));
}

typedef struct {
    u8 pad0[0x38];
    u16 unk38;
} S227AF8_arg0;

void ChrObjSetFlags2Guest(S227AF8_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        arg0->unk38 = (u16) ((arg0->unk38) | arg1);
        return;
    }
    arg0->unk38 = (u16) ((arg0->unk38) & (~arg1));
}
