#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Status;

extern s32 gFieldTexList;

s32 MenuLoadTexture(s32 arg) {
    Status *status = (*(Status * (**)(void))func_00259440Slot)();
    s32 tries = 0;
    s32 result;

    while (1) {
        result = njLoadTexture(arg);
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
    func_002590A8(gFieldTexList, 0x200);
    return result;
}
