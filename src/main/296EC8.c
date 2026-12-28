/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} sceCdRMode;

extern s32 D_003F9F88;
extern sceCdRMode D_003F9F98;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);

s32 sceCdStInit(u32 arg0, u32 arg1, void *arg2) {
    D_003F9F88 = 0;
    return sceCdStream(arg0, arg1, arg2, 5, &D_003F9F98);
}
