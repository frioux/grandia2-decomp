/* Parked: score 75. The battle frame loop; the first wait loop is not aligned as on the disc. */
#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;           /* +0x8 */
    u32 unkC;
    u32 pressed;        /* +0x10 */
    u32 released;
    u32 unk18[7];
} Pad;

typedef struct Movie Movie;

typedef struct {
    u8 pad0[0x28];
    void (*pause)(Movie *, s32);
} MovieFuncs;

struct Movie {
    MovieFuncs *funcs;
};

extern s32 D_00161894;
extern s32 D_00164B48;          /* 0 running, 1 one frame, 2 paused */
extern volatile u32 btlFlags;
extern volatile s32 D_0016C31C; /* display frames gone by since the last one */
extern f32 D_0016C320;          /* steps still to run */
extern Pad btlPads[2];
extern s32 D_00161890;
extern s32 D_00161888;
extern s32 D_0016188C;
extern s32 btlFrameCount;
extern s32 D_00161884;
extern s32 btlStartMode;
extern void *btlReadFile;
extern Movie *btlMoviePlayer;
extern u8 btlOptions[];

extern void func_00114ED8(void);
extern void func_00126A10(void);
extern void func_00123750(void);
extern void TutorialUpdate(void);
extern void func_00118650(void);
extern void func_0011B6A0(void);
extern void FxTraceUpdate(void);
extern void func_0015E070(void);
extern void func_0012B4E0(void);
extern void func_001203A0(void);
extern void func_00120758(void);
extern void PtclBtlDustUpdate(void);
extern void func_00132410(void);
extern void func_0013ADF8(void);
extern void func_0013DD70(void);
extern void func_001361E8(void);
extern void func_00117868(void);
extern void SoundUpdate(void);
extern void func_0011B7E0(void);
extern void func_00130E40(void);
extern void func_0015E210(void);
extern void func_0012BA08(void);
extern void func_0012CA30(void);
extern void func_001324E8(void);
extern void func_001204C0(void);
extern void func_001207F8(void);
extern void func_0012BD50(void);
extern void EnvFlareDraw(void);
extern void func_001159E0(void);
extern void func_0013B598(void);
extern void func_0013DDA0(void);
extern void BtlHudDraw(void);
extern void func_00117890(void);
extern void SoundListenerFromCamera(void);
extern void func_0010E3F0(void);
extern void func_0014DEA8(void);
extern void func_00144880(void);
extern void func_00108FA8(void);
extern void func_00114E50(void);
extern void func_0010F3B0(void);
extern void func_00108AF0(void);
extern void func_0010AC08(void);

/* One frame of the battle: runs the logic once for each display frame that has
 * passed, then draws, then handles leaving and pausing. Returns -1 once the
 * battle is over. */
/* Spins until a display frame has gone by (matching quirk, the test is written twice). */
static inline void WaitVsync(void) {
    if (D_0016C31C <= 0) {
        do {
        } while (D_0016C31C <= 0);
    }
}

s32 func_00109038(void) {
    ((void (*)(void)) *(s32 *)sdUpdateSlot)();
    if (D_00161894 != 0) {
        func_00114ED8();
    }
    if (D_00164B48 != 2) {
        if (btlFlags & 0x40000) {
            D_0016C320 += D_0016C31C;
        } else {
            D_0016C320 += 1.0f;
        }
    } else {
        D_0016C320 = 1.0f;
    }
    btlPads[0] = *((Pad * (*)(s32)) *(s32 *)padGetPeripheralSlot)(1);
    btlPads[1] = *((Pad * (*)(s32)) *(s32 *)pdGetPeripheralSlot)(6);
    while (D_0016C320 > 0.0f) {
        func_00126A10();
        func_00123750();
        if (D_00164B48 != 2) {
            TutorialUpdate();
            if (D_00161890 <= 0) {
                func_00118650();
                func_0011B6A0();
                FxTraceUpdate();
                func_0015E070();
                func_0012B4E0();
                func_001203A0();
                func_00120758();
                PtclBtlDustUpdate();
                func_00132410();
                D_00161890 = D_00161888;
            } else {
                D_00161890--;
            }
            func_0013ADF8();
            func_0013DD70();
            func_001361E8();
            func_00117868();
            SoundUpdate();
            btlFrameCount++;
            if (D_0016188C > 0) {
                if (--D_0016188C <= 0) {
                    D_0016188C = 0;
                    D_00161888 = 0;
                    D_00161890 = 0;
                }
            }
        }
        btlPads[1].released = 0;
        btlPads[1].pressed = 0;
        btlPads[0].released = 0;
        btlPads[0].pressed = 0;
        D_0016C320 -= 1.0f;
    }
    if (D_00164B48 != 2) {
        btlFrameCount--;
    }
    D_0016C31C = 0;
    {
        Pad *pad = ((Pad * (*)(s32)) *(s32 *)padGetPeripheralSlot)(1);

        btlPads[0].pressed = pad->pressed;
        btlPads[0].released = pad->released;
        pad = ((Pad * (*)(s32)) *(s32 *)pdGetPeripheralSlot)(6);
        btlPads[1].pressed = pad->pressed;
        btlPads[1].released = pad->released;
    }
    ((void (*)(void)) *(s32 *)njFogEnableSlot)();
    ((void (*)(s32)) *(s32 *)njTextureFilterModeSlot)(1);
    func_0011B7E0();
    func_00130E40();
    func_0015E210();
    func_0012BA08();
    func_0012CA30();
    func_001324E8();
    ((void (*)(void)) *(s32 *)njFogDisableSlot)();
    func_001204C0();
    func_001207F8();
    func_0012BD50();
    EnvFlareDraw();
    func_001159E0();
    ((void (*)(s32)) *(s32 *)njTextureFilterModeSlot)(0);
    func_0013B598();
    func_0013DDA0();
    BtlHudDraw();
    func_00117890();
    SoundListenerFromCamera();
    func_0010E3F0();
    func_0014DEA8();
    if (D_00161884 == 0) {
        func_00144880();
    }
    if (D_00161884 < 0) {
        return -1;
    }
    if (D_00161884 != 0 || ((btlOptions[0x53D] & 0x80) && (btlPads[1].held & 0x30000) == 0x30000 && (btlPads[1].pressed & 8))) {
        if (btlStartMode == 1) {
            ((void (*)(void *)) *(s32 *)afsCloseSlot)(btlReadFile);
            func_00108FA8();
            return -1;
        }
        ((void (*)(s32)) *(s32 *)sdStopSlot)(0x7E);
        ((void (*)(void *)) *(s32 *)afsCloseSlot)(btlReadFile);
        func_00114E50();
        ((void (*)(void)) *(s32 *)njReleaseTextureAllSlot)();
        func_0010F3B0();
        ((void (*)(void)) *(s32 *)func_0025E270Slot)();
        ((void (*)(s32)) *(s32 *)func_0025E2A0Slot)(3);
        ((void (*)(s32, s32, s32)) *(s32 *)njInitPrintSlot)(0, 0, 0);
        ((void (*)(s32)) *(s32 *)njPrintSizeSlot)(0xE);
        func_00108AF0();
        {
            s32 result = -1;

            if (D_00161884 >= 0) {
                result = 0;
            }
            return result;
        }
    }
    if ((btlPads[1].pressed & 8) && (btlOptions[0x53D] & 0x80)) {
        if (D_00164B48 == 0) {
            D_00164B48 = 1;
        } else {
            D_00164B48 = 0;
            if (btlMoviePlayer != NULL) {
                btlMoviePlayer->funcs->pause(btlMoviePlayer, 0);
            }
        }
    } else if (D_00164B48 != 0) {
        if (btlMoviePlayer != NULL && D_00164B48 == 1) {
            btlMoviePlayer->funcs->pause(btlMoviePlayer, 1);
        }
        D_00164B48 = 2;
        if (btlPads[1].pressed & 0x200) {
            D_00164B48 = 1;
        }
        if ((btlPads[1].held & 6) == 6) {
            func_0010AC08();
        }
    }
    if (D_00164B48 != 2) {
        btlFrameCount++;
    }
    if (D_00161894 == 0) {
        if (btlFlags & 0x200000) {
            if (D_0016C31C <= 0) {
            wait:
                if (D_0016C31C <= 0) {
                    goto wait;
                }
            }
        }
    } else {
        WaitVsync();
    }
    if (btlFlags & 0x20000) {
        return ((s32 (*)(void)) *(s32 *)func_0025E1F0_2Slot)();
    }
    return 0;
}
