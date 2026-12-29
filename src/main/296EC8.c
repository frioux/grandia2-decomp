/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_cd.h"

extern s32 _sceCdStreamMode;
extern sceCdRMode _sceCdStRMode;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);

s32 sceCdStInit(u32 arg0, u32 arg1, void *arg2) {
    _sceCdStreamMode = 0;
    return sceCdStream(arg0, arg1, arg2, 5, &_sceCdStRMode);
}
