#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    s32 unk10;
    f32 unk14;
} S249860;
typedef struct {
    u8 pad0[0x24];
    void *obj;
} S249868;
typedef struct {
    u8 pad0[0xC];
    void *obj;
} S24986C;
typedef struct {
    f32 frame;
} S249814;

extern S249860 *gMiniGamePlayer;
extern S249860 *gMiniGameRival;
extern S249868 *gMiniGamePlayerActor;
extern S24986C *gMiniGameRivalActor;
extern S249814 gMiniGameArm;
extern f32 gMiniGameArmBoost;
extern s16 gMiniGameClockMinutes;
extern s16 gMiniGameClockSeconds;
extern s16 gMiniGameClockFrames;
extern s16 gMiniGameStartTiming;
extern s16 gFieldBarSlideFrame;
extern s16 gMiniGameGoTimer;
extern s16 gMiniGameSoundCount;
extern s16 gMiniGameSoundDelay;
extern s16 gMiniGameFallSoundDone;
extern s16 gMiniGameEmptySoundDone;
extern s16 gMiniGameSoundTimer;
extern s16 gMiniGameBoostTimer;
extern s32 gMiniGameSound;
extern void ChrObjSetMotionFrameMiniGame(void *, f32);
extern s32 SndAlloc(s32);

void MiniGameRoundReset(void) {
    f32 frame;

    gMiniGameArm.frame = 0.0f;
    gMiniGameArmBoost = 6.0f;
    gMiniGamePlayer->x = 65535.0f;
    gMiniGamePlayer->unk14 = 0.0f;
    gMiniGamePlayer->y = 0.0f;
    gMiniGameSoundCount = 0;
    gMiniGameSoundDelay = 0;
    gMiniGameFallSoundDone = 0;
    gMiniGameEmptySoundDone = 0;
    gMiniGameSoundTimer = 0;
    gFieldBarSlideFrame = 0;
    gMiniGameGoTimer = 0;
    gMiniGameBoostTimer = 0;
    gMiniGameClockMinutes = 0;
    gMiniGameClockSeconds = 0;
    gMiniGameClockFrames = 0;
    gMiniGameStartTiming = 0;
    gMiniGamePlayer->unk10 = 0;
    frame = gMiniGameArm.frame;
    ChrObjSetMotionFrameMiniGame(gMiniGamePlayerActor->obj, frame);
    gMiniGameRival->x = 65535.0f;
    gMiniGameRival->unk14 = frame;
    gMiniGameRival->y = frame;
    gMiniGameRival->unk10 = 0;
    ChrObjSetMotionFrameMiniGame(gMiniGameRivalActor->obj, frame);
    gMiniGameSound = SndAlloc(0x6C2);
}
