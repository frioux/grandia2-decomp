/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_cd.h"

extern s32 _sceCdDebug;
extern sceCdRMode _sceCdStRMode;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);
void printf(const char *, ...);
extern char D_004005E0[];

s32 sceCdStStat(void) {
    if (_sceCdDebug > 0) {
        printf(D_004005E0);
    }
    return sceCdStream(0, 0, NULL, 6, &_sceCdStRMode);
}
