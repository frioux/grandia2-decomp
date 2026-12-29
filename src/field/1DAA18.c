#include "common.h"

extern void SndFree(s32);
extern s32 gChrTenantSpecialSounds[];
extern s32 gChrTenantSpecialSounds2[];

/* Frees the sound in the slot, if there is one. */
void ChrTenantSoundFree(s32 slot) {
    s32 *sound = &gChrTenantSpecialSounds[slot];

    if (*sound != -1) {
        SndFree(*sound);
        *sound = -1;
    }
}

void ChrTenantSoundFreeSecond(s32 slot) {
    s32 *sound = &gChrTenantSpecialSounds2[slot];

    if (*sound != -1) {
        SndFree(*sound);
        *sound = -1;
    }
}
