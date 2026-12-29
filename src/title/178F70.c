#include "common.h"
#include "title_menu.h"
#include "field_draw.h"
#include "sound_slots.h"
#include "slots.h"

extern u32 gTitleIdleFrames;
extern s32 gTitleExitFrames;
extern u32 gTitleCardFlags;
extern NJS_SPRITE gTitleSprite;
extern s32 gTitleSoundHandles;
extern ScreenFade titleFade;
extern s8 gTitleFading;
extern u8 gTitleState;
extern s32 gTitleResult;
extern s32 gTitleDebugMenu;
extern Pad *titlePad;
extern u8 titleTextTexList[];
extern s32 gTitleFadeFrames;

extern void TitlePrintDebugInfo(void);
extern void FadeGet(s32 *color, f32 *alpha);
extern void FadeBegin(s32 mode);
extern void FadeDraw(ScreenFade *p);
extern void CardScreenOpen(void);
extern s32 CardFreeGraphics(void);
extern void CardPageUpdate(void);
extern void TitleDrawLoadScreen(void);
extern void CardCheckPorts(s32 player, u32 *mask);
extern void TitleSetupCardWarning(s32 which);
extern void TitleDrawCardWarning(s32 which);
extern void TitlePressStartUpdate(void);
extern void TitleDrawPrompt(void);
extern void TitleMenuSelectUpdate(void);
extern void TitleDrawMenuItems(void);
extern void TitleDebugMenuUpdate(void);
extern void TitleDrawDebugMenu(void);
extern void TitleDebugMenuCursor(void);
extern void MenuBackgroundDraw(void);
extern void SoundUpdateSlots(void);
extern s32 SoundPlay(s32 handle, s32 sound);
extern s32 SoundSetVolume(s32 handle, s32 volume, s32 time);
extern void SoundStopAll(void);
extern s8 TitleIsDebugMode(void);

#define DRAW_SPRITE(s, n, pri) njDrawSprite2D(s, n, pri, 0x21)

s32 TitleMenuUpdate(void) {
    SoundStatus status;
    s32 color;
    f32 alpha;
    Pad *pad;
    u32 flags;
    u32 time;

    (*(void (**)(s32))njTextureFilterModeSlot)(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    if (TitleIsDebugMode() != 0) {
        TitlePrintDebugInfo();
    }
    (*(void (**)(s32, SoundStatus *))sdGetStatusSlot)(gTitleSoundHandles, &status);
    if (status.state == 2) {
        SoundPlay(gTitleSoundHandles, 0x6BC);
        SoundSetVolume(gTitleSoundHandles, 0xFF, 0);
    }
    titlePad = padGetPeripheral(1);
    if (TitleIsDebugMode() != 0) {
        pad = pdGetPeripheral(6);
    }
    if (TitleIsDebugMode() != 0 && (pad->held & 0x202) && (pad->pressed & 8)) {
        gTitleDebugMenu = ~gTitleDebugMenu & 1;
    }
    if (titlePad->pressed != 0) {
        gTitleIdleFrames = 0;
    }
    FadeDraw(&titleFade);
    FadeGet(&color, &alpha);
    switch (gTitleState) {
    case 0x0:
        if (alpha == 0.0f) {
            TitlePressStartUpdate();
        }
    case 0xF0:
        TitleDrawPrompt();
        break;
    case 0x1:
        if (alpha == 0.0f) {
            TitleMenuSelectUpdate();
        }
    case 0xF1:
        TitleDrawMenuItems();
        break;
    case 0x2:
        if (alpha == 0.0f) {
            TitleDebugMenuCursor();
            TitleDebugMenuUpdate();
        }
        TitleDrawDebugMenu();
        break;
    case 0x3:
        if (alpha == 0.0f) {
            CardPageUpdate();
        }
        if ((gTitleState & 0xF) != 3 && gTitleState != 6) {
            break;
        }
    case 0xF3:
        TitleDrawLoadScreen();
        MenuBackgroundDraw();
        break;
    case 0x5:
        if (alpha == 1.0f) {
            gTitleFadeFrames++;
        } else {
            gTitleFadeFrames = 0;
            TitleDrawMenuItems();
        }
        if (gTitleFadeFrames >= 4) {
            CardScreenOpen();
            FadeBegin(0);
            gTitleState = 3;
        }
        break;
    case 0x6:
        if (alpha == 1.0f) {
            gTitleFadeFrames++;
        } else {
            gTitleFadeFrames = 0;
            TitleDrawLoadScreen();
            MenuBackgroundDraw();
        }
        if (gTitleFadeFrames >= 4) {
            CardFreeGraphics();
            FadeBegin(0);
            gTitleState = 1;
        }
        break;
    case 0x7:
        if (titlePad->pressed & 8) {
            gTitleState = 0xF7;
            gTitleFading = -1;
            FadeBegin(1);
        }
    case 0xF7:
        TitleDrawCardWarning(0);
        break;
    case 0x8:
        if (titlePad->pressed & 8) {
            gTitleState = 0xF8;
            gTitleFading = -1;
            FadeBegin(1);
        }
    case 0xF8:
        TitleDrawCardWarning(1);
        break;
    }
    if ((gTitleState & 0xF) != 3 && gTitleState != 4 && (gTitleState & 0xF) < 6) {
        gTitleSprite.p.x = 0.0f;
        gTitleSprite.p.y = 0.0f;
        DRAW_SPRITE(&gTitleSprite, 0, -32.0f);
        gTitleSprite.p.x = 95.0f;
        gTitleSprite.p.y = 384.0f;
        DRAW_SPRITE(&gTitleSprite, 1, -16.0f);
        gTitleSprite.p.x = 163.0f;
        gTitleSprite.p.y = 416.0f;
        DRAW_SPRITE(&gTitleSprite, 0xD, -16.0f);
    }
    if (gTitleState == 0 && gTitleFading != -1) {
        time = ++gTitleIdleFrames;
        flags = **(u32 **)0x104018;
        if (!(flags & 1)) {
            if (time >= 0x384) {
                if (gTitleResult != 0) {
                    gTitleResult = (gTitleResult << 16) + 4;
                } else {
                    gTitleResult = 2;
                }
                gTitleFading = -1;
                FadeBegin(1);
            }
        } else if (time >= 0x258) {
            switch ((flags >> 16) & 1) {
            case 0:
                gTitleResult = 0x20004;
                break;
            case 1:
                gTitleResult = 0x30004;
                break;
            }
            gTitleFading = -1;
            FadeBegin(1);
            **(u32 **)0x104018 ^= 0x10000;
        }
    }
    if (gTitleFading == -1) {
        if (++gTitleExitFrames >= 0x1E) {
            if ((u8)(gTitleState + 0x10) < 2) {
                CardCheckPorts(0xFF, &gTitleCardFlags);
                if (!(gTitleCardFlags & 0xFF)) {
                    gTitleExitFrames = 0;
                    gTitleFading = 0;
                    TitleSetupCardWarning(0);
                    FadeBegin(0);
                    gTitleState = 7;
                    SoundStopAll();
                } else if (!(gTitleCardFlags & 0xFFFF00)) {
                    gTitleExitFrames = 0;
                    gTitleFading = 0;
                    TitleSetupCardWarning(1);
                    FadeBegin(0);
                    gTitleState = 8;
                    SoundStopAll();
                }
            }
            if ((u8)(gTitleState + 9) < 2) {
                (*(void (**)(u8 *))njReleaseTextureSlot)(titleTextTexList);
            }
            if (gTitleState == 0xF3) {
                CardFreeGraphics();
            }
            if (gTitleState != 7 && gTitleState != 8) {
                SoundStopAll();
                return -1;
            }
        }
    }
    SoundUpdateSlots();
    return 0;
}
