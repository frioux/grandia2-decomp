#include "common.h"
#include "slots.h"
#include "field_pad.h"

typedef struct {
    f32 unk0;
    u8 pad4[0xC];
    s32 unk10;
    f32 unk14;
} S249860;

typedef struct {
    u8 pad0[0x18];
    u16 unk18;
} S22C9F0Info;

extern S249860 *gMiniGamePlayer;
extern s16 gMiniGameBoostTimer;

void MiniGamePlayerUpdate(void) {
    S22C9F0Info *info = (*(S22C9F0Info *(**)(s32))pdGetPeripheralSlot)(0);

    if ((gFieldPad->pressed & 4) && gMiniGamePlayer->unk0 < 65535.0f) {
        gMiniGameBoostTimer = 6;
        gMiniGamePlayer->unk10 += 6;
        if (gMiniGamePlayer->unk10 > 100) {
            gMiniGamePlayer->unk10 = 100;
        }
    }
    if (gMiniGameBoostTimer > 0 || gMiniGamePlayer->unk0 <= 0.0f) {
        gMiniGameBoostTimer--;
        gMiniGamePlayer->unk14 = 0.0f;
    } else {
        gMiniGamePlayer->unk14 = info->unk18;
    }
}

typedef struct {
    f32 x;
    u8 pad4[0x10];
    f32 y;
} S249864;

extern S249864 *gMiniGameRival;
extern s16 gMiniGameLevel;
extern f32 gMiniGameRivalFinishValues[];
extern f32 gMiniGameRivalPhaseValues[][4];
extern s16 gMiniGameRivalPhaseTimer;
extern s16 gMiniGameRivalPhase;
extern f32 RandSpreadMiniGame(f32);

void MiniGameRivalUpdate(void) {
    f32 v;
    f32 r;

    if (gMiniGameRival->x <= 0.0f) {
        v = RandSpreadMiniGame(30.0f);
        gMiniGameRival->y = gMiniGameRivalFinishValues[gMiniGameLevel] + v;
        return;
    }
    if (gMiniGameRivalPhaseTimer <= 0) {
        gMiniGameRivalPhaseTimer = (s32)RandSpreadMiniGame(60.0f) + 90;
        r = syRand() * (1.0f / 32768.0f);
        if (r < 0.2) {
            gMiniGameRivalPhase = 0;
        } else if (r < 0.5) {
            gMiniGameRivalPhase = 1;
        } else if (r < 0.8) {
            gMiniGameRivalPhase = 2;
        } else {
            gMiniGameRivalPhase = 3;
        }
    }
    gMiniGameRivalPhaseTimer--;
    v = RandSpreadMiniGame(30.0f);
    gMiniGameRival->y = gMiniGameRivalPhaseValues[gMiniGameLevel][gMiniGameRivalPhase] + v;
}
