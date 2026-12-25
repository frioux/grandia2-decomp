#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Status;

extern s32 D_00239890;

s32 func_001A2048(s32 arg) {
    Status *status = (*(Status * (**)(void))0x1006F0)();
    s32 tries = 0;
    s32 result;

    while (1) {
        result = (*(s32 (**)(s32))0x10077C)(arg);
        if (status->unk8 != 0) {
            return -1;
        }
        if (status->unkC != 0) {
            return -1;
        }
        if (status->unk10 != 0) {
            return -1;
        }
        tries++;
        if (result != -1 || tries >= 0xB) {
            break;
        }
    }
    (*(void (**)(s32, s32))0x100684)(D_00239890, 0x200);
    return result;
}
