#include "common.h"

typedef struct {
    u8 unk0[0x74];
    s32 skill;
    u8 unk78[0x50];
    f32 gauge;
    u8 unkCC[0x188];
} Actor;

extern Actor D_00161B18[];
extern Actor D_00162468[];
extern s32 D_001655D0;
extern s32 D_00165640;
extern s32 D_00165644;
extern u8 D_0016AB08[];
extern u8 D_0016AB1C[];
extern s32 D_001708F8;
extern s32 gSpecialBattle;
extern void CameraStart(s32, s32, s32, void (*)());
extern void MessageShow(u8 *, s32, s32);
extern void MusicPlayStream(s32);
extern void PanelSetValue(s32, s32, s32);
extern void TutorialStart(void);
extern void func_00117848(s32, s32, s32, s32);
extern void func_001331D8(s32);
extern void IpGaugeSetShown(s32);
extern s32 func_00146C80(void);
extern void BtlStartCamDefault();
extern void BtlStartCamSurprised();
extern void BtlStartCamForestall();
extern void func_00147998();
extern void func_00147BB0();

void func_00146F30(void) {
    s32 *timer = &D_001708F8;
    s32 i;
    Actor *actor;

    switch (D_00165644) {
    case 0:
        func_00117848(1, 0xFF000000, 0, 2);
        CameraStart(0, 0, 0, BtlStartCamDefault);
        if ((u32)(gSpecialBattle - 0xC) < 2) {
            CameraStart(0, 0, 0, func_00147BB0);
            MusicPlayStream(0x69A);
        } else if (gSpecialBattle == 0xB) {
            CameraStart(0, 0, 0, func_00147BB0);
            MusicPlayStream(0x69D);
        } else if (gSpecialBattle == 0xA) {
            CameraStart(0, 0, 0, func_00147BB0);
            MusicPlayStream(0x69E);
        } else if ((u32)(gSpecialBattle - 1) < 9) {
            CameraStart(0, 0, 0, func_00147998);
            if (gSpecialBattle == 4) {
                MusicPlayStream(0x69C);
            } else if (gSpecialBattle == 9) {
                MusicPlayStream(0x69F);
            } else if (gSpecialBattle == 8) {
                MusicPlayStream(0x6A0);
            } else {
                MusicPlayStream(0x69B);
            }
        } else if (D_001655D0 == 2) {
            MusicPlayStream(0x295);
            CameraStart(0, 0, 0, BtlStartCamSurprised);
        } else {
            if (D_001655D0 == 1) {
                CameraStart(0, 0, 0, BtlStartCamForestall);
            }
            MusicPlayStream(0x294);
        }
        *timer = 0;
        D_00165644++;
    case 1:
        if (++*timer == 2) {
            if (D_001655D0 == 1) {
                MessageShow(D_0016AB08, 0x14, 0xB4);
            } else if (D_001655D0 == 2) {
                MessageShow(D_0016AB1C, 0x14, 0xB4);
            }
        }
        if (*timer >= 0x80) {
            *timer = 0;
            D_00165644++;
        }
        break;
    case 2:
        break;
    }
    if (func_00146C80() == 1 && D_00165644 == 2) {
        D_00165640 = 0x80;
        D_00165644 = 0;
        func_001331D8(1);
        PanelSetValue(4, 0x10, 1);
        IpGaugeSetShown(1);
        if (D_001655D0 == 2) {
            Actor *member;
            s32 j;

            for (j = 0, member = D_00161B18; j < 4; j++, member++) {
                member->gauge += 0.5f;
            }
        }
        if (gSpecialBattle >= 0x65) {
            TutorialStart();
        }
        actor = D_00162468;
        for (i = 0; i < 8; i++) {
        }
        actor->skill = 5;
    }
}
