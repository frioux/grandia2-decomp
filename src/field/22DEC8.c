#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0xC];
    f32 scale;
} S249860;

extern s16 gMiniGameStartTiming;
extern S249860 *gMiniGamePlayer;
extern S249860 *gMiniGameRival;

void MiniGameSetScales(void) {
    s32 step = abs(gMiniGameStartTiming - 2);

    if (step >= 7) {
        gMiniGamePlayer->scale = 0.5f;
        gMiniGameRival->scale = 1.0f;
    } else {
        switch (step) {
        case 6:
            gMiniGamePlayer->scale = 0.6f;
            gMiniGameRival->scale = 1.0f;
            break;
        case 5:
            gMiniGamePlayer->scale = 0.7f;
            gMiniGameRival->scale = 1.0f;
            break;
        case 4:
            gMiniGamePlayer->scale = 0.8f;
            gMiniGameRival->scale = 1.0f;
            break;
        case 3:
            gMiniGamePlayer->scale = 0.9f;
            gMiniGameRival->scale = 1.0f;
            break;
        case 2:
            gMiniGamePlayer->scale = 1.0f;
            gMiniGameRival->scale = 0.9f;
            break;
        case 1:
            gMiniGamePlayer->scale = 1.0f;
            gMiniGameRival->scale = 0.7f;
            break;
        case 0:
            gMiniGamePlayer->scale = 1.0f;
            gMiniGameRival->scale = 0.5f;
            break;
        }
    }
}

extern s16 gMiniGameState;
extern s16 gMiniGameSoundCount;
extern s16 gMiniGameSoundDelay;
extern s16 gMiniGameFallSoundDone;
extern s16 gMiniGameEmptySoundDone;
extern s16 gMiniGameSoundTimer;
extern f32 gMiniGameArm;
extern s32 SndAlloc(s32);
extern s32 SndPlay(s32, s32);

void MiniGameSoundUpdate(void) {
    if (gMiniGameSoundCount > 0) {
        if (gMiniGameSoundDelay == 0) {
            SndPlay(SndAlloc(0xDBF), 0xDBF);
            if (--gMiniGameSoundCount > 0) {
                gMiniGameSoundDelay = 7;
            }
        } else {
            gMiniGameSoundDelay--;
        }
    }
    if (gMiniGameState == 0x13) {
        if (gMiniGameFallSoundDone == 0 && gMiniGameArm < -200.0f) {
            SndPlay(SndAlloc(0xDC1), 0xDC1);
            gMiniGameFallSoundDone = 1;
        }
        if (gMiniGameEmptySoundDone == 0 && *(f32 *)gMiniGamePlayer < 1.0f) {
            SndPlay(SndAlloc(0xDC2), 0xDC2);
            gMiniGameEmptySoundDone = 1;
        }
        if (240.0f < ((f32 *)gMiniGamePlayer)[1]) {
            if (++gMiniGameSoundTimer > 60) {
                SndPlay(SndAlloc(0xDC3), 0xDC3);
                gMiniGameSoundTimer = -90;
            }
        } else if (gMiniGameSoundTimer > 0) {
            gMiniGameSoundTimer--;
        } else if (gMiniGameSoundTimer < 0) {
            gMiniGameSoundTimer++;
        }
    }
}
