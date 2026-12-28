/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} sceCdRMode;

extern s32 D_003F9F88;
s32 func_00297228(u32, u32, void *, s32, sceCdRMode *);

s32 func_00296EF8(u32 arg0, sceCdRMode *arg1) {
    D_003F9F88 = 1;
    return func_00297228(arg0, 0, NULL, 1, arg1);
}
