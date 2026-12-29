/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_cd.h"

extern sceCdRMode _sceCdStRMode;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);

s32 sceCdStSeekF(u32 arg0) {
    return sceCdStream(arg0, 0, NULL, 9, &_sceCdStRMode);
}
