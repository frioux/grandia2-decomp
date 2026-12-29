#include "common.h"
#include "slots.h"

extern s32 btlAbortStatus;
extern s32 btlStartMode;
extern void *btlWorkBuffer;
extern void *btlTextureMemory;
extern void *btlEggSpells;
extern void *btlChrSkills;
extern void *btl3dWork;
extern void *btlMatrixStack;
extern void *D_0016C318;
extern void BtlMovieExit(void);
extern void SoundStopAll(void);
extern void BattlePoolFreeAll(void);


void BtlFreeMemory(void) {
    if (btlAbortStatus >= -1) {
        BtlMovieExit();
        SoundStopAll();
        BattlePoolFreeAll();
    }
    if (btlStartMode == 0) {
        memFree(btl3dWork);
        memFree(btlTextureMemory);
        func_0025E1F8();
        func_00258FB8();
        memFree(btlChrSkills);
        memFree(btlEggSpells);
    }
    memFree(btlMatrixStack);
    memFree(D_0016C318);
    if (btlWorkBuffer != 0) {
        memFree(btlWorkBuffer);
    }
    njSetVSyncFunction(0);
    thSetDrawFrameCallback(0);
    NO_TAIL_CALL();
}

/* Reads a decimal number from the battle configuration text, and with
 * `skip` 1 the rest of its line. */
s32 UtilReadInt(char **cursor, s32 skip) {
    s32 value = 0;
    u32 zero;

    while (**cursor == ' ' || **cursor == '\t') {
        (*cursor)++;
    }
    while ((u8)(**cursor - '0') < 10) {
        zero = '0';
        value *= 10;
        value = value - zero + **cursor;
        (*cursor)++;
    }
    if (skip == 1) {
        while (**cursor != '\n') {
            ++*cursor;
        }
        ++*cursor;
    }
    return value;
}
