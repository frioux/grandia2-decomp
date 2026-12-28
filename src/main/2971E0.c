/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} sceCdRMode;

extern s32 _sceCdDebug;
extern sceCdRMode D_003F9F98;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);
void printf(const char *, ...);
extern char D_004005E0[];

s32 sceCdStStat(void) {
    if (_sceCdDebug > 0) {
        printf(D_004005E0);
    }
    return sceCdStream(0, 0, NULL, 6, &D_003F9F98);
}
