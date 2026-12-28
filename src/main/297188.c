/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} sceCdRMode;

extern s32 D_003F9F40;
extern s32 D_003F9F88;
extern sceCdRMode D_003F9F98;
s32 func_00297228(u32, u32, void *, s32, sceCdRMode *);
void printf(const char *, ...);
extern char D_004005C8[];

s32 sceCdStResume(void) {
    D_003F9F88 = 1;
    if (D_003F9F40 > 0) {
        printf(D_004005C8);
    }
    return func_00297228(0, 0, NULL, 8, &D_003F9F98);
}
