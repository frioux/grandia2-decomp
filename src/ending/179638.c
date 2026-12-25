#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Status17FC98;
extern u8 D_0017FC98[];

s32 func_00179638(s32 a) {
    s32 tries = 0;
    Status17FC98 *p;
    s32 result;

    (*(s32 (**)(u8 *, s32))0x100684)(D_0017FC98, 0x80);
    p = (*(Status17FC98 *(**)(void))0x1006F0)();
    do {
        result = (*(s32 (**)(s32))0x10077C)(a);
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
