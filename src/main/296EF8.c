/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_cd.h"

extern s32 D_003F9F88;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);

s32 sceCdStStart(u32 arg0, sceCdRMode *arg1) {
    D_003F9F88 = 1;
    return sceCdStream(arg0, 0, NULL, 1, arg1);
}
