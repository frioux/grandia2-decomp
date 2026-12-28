/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_cd.h"

extern sceCdRMode D_003F9F98;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);

s32 sceCdStSeekF(u32 arg0) {
    return sceCdStream(arg0, 0, NULL, 9, &D_003F9F98);
}
