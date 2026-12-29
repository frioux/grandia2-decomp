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
extern S249868 *D_00249868;
extern S24986C *D_0024986C;
extern S249814 gMiniGameArm;
extern f32 D_00249818;
extern s16 D_0024981C;
extern s16 D_0024981E;
extern s16 D_00249820;
extern s16 D_00249822;
extern s16 gFieldBarSlideFrame;
extern s16 D_00249828;
extern s16 gMiniGameSoundCount;
extern s16 gMiniGameSoundDelay;
extern s16 gMiniGameFallSoundDone;
extern s16 gMiniGameEmptySoundDone;
extern s16 gMiniGameSoundTimer;
extern s16 gMiniGameBoostTimer;
extern s32 D_0023B390;
extern void ChrObjSetMotionFrameMiniGame(void *, f32);
extern s32 SndAlloc(s32);

void func_0022D960(void) {
    f32 frame;

    gMiniGameArm.frame = 0.0f;
    D_00249818 = 6.0f;
    gMiniGamePlayer->x = 65535.0f;
    gMiniGamePlayer->unk14 = 0.0f;
    gMiniGamePlayer->y = 0.0f;
    gMiniGameSoundCount = 0;
    gMiniGameSoundDelay = 0;
    gMiniGameFallSoundDone = 0;
    gMiniGameEmptySoundDone = 0;
    gMiniGameSoundTimer = 0;
    gFieldBarSlideFrame = 0;
    D_00249828 = 0;
    gMiniGameBoostTimer = 0;
    D_0024981C = 0;
    D_0024981E = 0;
    D_00249820 = 0;
    D_00249822 = 0;
    gMiniGamePlayer->unk10 = 0;
    frame = gMiniGameArm.frame;
    ChrObjSetMotionFrameMiniGame(D_00249868->obj, frame);
    gMiniGameRival->x = 65535.0f;
    gMiniGameRival->unk14 = frame;
    gMiniGameRival->y = frame;
    gMiniGameRival->unk10 = 0;
    ChrObjSetMotionFrameMiniGame(D_0024986C->obj, frame);
    D_0023B390 = SndAlloc(0x6C2);
}
