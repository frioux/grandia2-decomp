#include "common.h"

extern s32 ScriptVarRead(s32, s32);
extern s16 gMiniGameState;
extern s16 gMiniGameLevel;

void MiniGameStart(void) {
    if (gMiniGameState == 0) {
        gMiniGameState = 1;
        gMiniGameLevel = ScriptVarRead(0, 0x13) & 7;
    }
}
