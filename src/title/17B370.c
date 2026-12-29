#include "common.h"
#include "slots.h"
extern void CardFreeTextures(void);
extern void func_001827B8(void);
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Status17FC98;
extern u8 D_00187CC0[];

void func_0017B370(void) {
    CardFreeTextures();
    func_001827B8();
}

s32 func_0017B390(s32 a) {
    s32 tries = 0;
    Status17FC98 *p;
    s32 result;

    (*(s32 (**)(u8 *, s32))func_002590A8Slot)(D_00187CC0, 0x80);
    p = func_00259440();
    do {
        result = njLoadTexture(a);
        if (p->unk8 != 0) {
            return -1;
        }
        if (p->unkC != 0) {
            return -1;
        }
        if (p->unk10 != 0) {
            return -1;
        }
        if (result != -1) {
            break;
        }
        tries++;
    } while (tries < 11);
    return result;
}
