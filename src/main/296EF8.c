/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_cd.h"

extern s32 _sceCdStreamMode;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);

s32 sceCdStStart(u32 arg0, sceCdRMode *arg1) {
    _sceCdStreamMode = 1;
    return sceCdStream(arg0, 0, NULL, 1, arg1);
}
