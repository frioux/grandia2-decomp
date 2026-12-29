#include "common.h"

typedef struct {
    u8 unk0[0x74];
    s32 skill;
    u8 unk78[0x50];
    f32 gauge;
    u8 unkCC[0x188];
} Actor;

extern Actor btlUnits[];
extern Actor btlEnemyUnits[];
extern s32 btlStartAdvantage;
extern s32 btlPhase;
extern s32 btlPhaseStep;
extern u8 D_0016AB08[];
extern u8 D_0016AB1C[];
extern s32 btlStartTimer;
extern s32 gSpecialBattle;
extern void CameraStart(s32, s32, s32, void (*)());
extern void MessageShow(u8 *, s32, s32);
extern void MusicPlayStream(s32);
extern void IpPanelSetMode(s32, s32, s32);
extern void TutorialStart(void);
extern void BtlFadeStart(s32, s32, s32, s32);
extern void BtlHudSetVisible(s32);
extern void IpGaugeSetShown(s32);
extern s32 BtlLoadAsyncStep(void);
extern void BtlStartCamDefault();
extern void BtlStartCamSurprised();
extern void BtlStartCamForestall();
extern void BtlSpecialIntroCamLookUp();
extern void BtlSpecialIntroCamPullBack();

void BtlStartUpdate(void) {
    s32 *timer = &btlStartTimer;
    s32 i;
    Actor *actor;

    switch (btlPhaseStep) {
    case 0:
        BtlFadeStart(1, 0xFF000000, 0, 2);
        CameraStart(0, 0, 0, BtlStartCamDefault);
        if ((u32)(gSpecialBattle - 0xC) < 2) {
            CameraStart(0, 0, 0, BtlSpecialIntroCamPullBack);
            MusicPlayStream(0x69A);
        } else if (gSpecialBattle == 0xB) {
            CameraStart(0, 0, 0, BtlSpecialIntroCamPullBack);
            MusicPlayStream(0x69D);
        } else if (gSpecialBattle == 0xA) {
            CameraStart(0, 0, 0, BtlSpecialIntroCamPullBack);
            MusicPlayStream(0x69E);
        } else if ((u32)(gSpecialBattle - 1) < 9) {
            CameraStart(0, 0, 0, BtlSpecialIntroCamLookUp);
            if (gSpecialBattle == 4) {
                MusicPlayStream(0x69C);
            } else if (gSpecialBattle == 9) {
                MusicPlayStream(0x69F);
            } else if (gSpecialBattle == 8) {
                MusicPlayStream(0x6A0);
            } else {
                MusicPlayStream(0x69B);
            }
        } else if (btlStartAdvantage == 2) {
            MusicPlayStream(0x295);
            CameraStart(0, 0, 0, BtlStartCamSurprised);
        } else {
            if (btlStartAdvantage == 1) {
                CameraStart(0, 0, 0, BtlStartCamForestall);
            }
            MusicPlayStream(0x294);
        }
        *timer = 0;
        btlPhaseStep++;
    case 1:
        if (++*timer == 2) {
            if (btlStartAdvantage == 1) {
                MessageShow(D_0016AB08, 0x14, 0xB4);
            } else if (btlStartAdvantage == 2) {
                MessageShow(D_0016AB1C, 0x14, 0xB4);
            }
        }
        if (*timer >= 0x80) {
            *timer = 0;
            btlPhaseStep++;
        }
        break;
    case 2:
        break;
    }
    if (BtlLoadAsyncStep() == 1 && btlPhaseStep == 2) {
        btlPhase = 0x80;
        btlPhaseStep = 0;
        BtlHudSetVisible(1);
        IpPanelSetMode(4, 0x10, 1);
        IpGaugeSetShown(1);
        if (btlStartAdvantage == 2) {
            Actor *member;
            s32 j;

            for (j = 0, member = btlUnits; j < 4; j++, member++) {
                member->gauge += 0.5f;
            }
        }
        if (gSpecialBattle >= 0x65) {
            TutorialStart();
        }
        actor = btlEnemyUnits;
        for (i = 0; i < 8; i++) {
        }
        actor->skill = 5;
    }
}
