/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_cd.h"

extern s32 _sceCdDebug;
extern s32 _sceCdStreamMode;
extern sceCdRMode _sceCdStRMode;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);
void printf(const char *, ...);
extern char D_004005B0[];

s32 sceCdStPause(void) {
    _sceCdStreamMode = 0;
    if (_sceCdDebug > 0) {
        printf(D_004005B0);
    }
    return sceCdStream(0, 0, NULL, 7, &_sceCdStRMode);
}
