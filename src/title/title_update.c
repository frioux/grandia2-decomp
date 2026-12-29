/* The title screen's state machine, one step a frame. */
#include "common.h"
#include "title_menu.h"
#include "field_draw.h"
#include "field_pad.h"
#include "snd_manager.h"
#include "slots.h"
#include "sys_vars.h"
#include "programs.h"

extern u32 gTitleIdleFrames;
extern s32 gTitleExitFrames;
extern u32 gTitleCardFlags;
extern NJS_SPRITE gTitleSprite;
extern SoundHandles gTitleSoundHandles;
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

/* steps and draws the current state; -1 when the program is done */
s32 TitleMenuUpdate(void) {
    SndStatus status;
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
    (*(void (**)(s32, SndStatus *))sdGetStatusSlot)(gTitleSoundHandles.music, &status);
    if (status.state == 2) {
        SoundPlay(gTitleSoundHandles.music, 0x6BC);
        SoundSetVolume(gTitleSoundHandles.music, 0xFF, 0);
    }
    titlePad = padGetPeripheral(1);
    if (TitleIsDebugMode() != 0) {
        pad = pdGetPeripheral(6);
    }
    if (TitleIsDebugMode() != 0 && (pad->held & 0x202) && (pad->pressed & PAD_START)) {
        gTitleDebugMenu = ~gTitleDebugMenu & 1;
    }
    if (titlePad->pressed != 0) {
        gTitleIdleFrames = 0;
    }
    FadeDraw(&titleFade);
    FadeGet(&color, &alpha);
    switch (gTitleState) {
    case TITLE_PRESS_START:
        if (alpha == 0.0f) {
            TitlePressStartUpdate();
        }
    case TITLE_LEAVING | TITLE_PRESS_START:
        TitleDrawPrompt();
        break;
    case TITLE_MENU:
        if (alpha == 0.0f) {
            TitleMenuSelectUpdate();
        }
    case TITLE_LEAVING | TITLE_MENU:
        TitleDrawMenuItems();
        break;
    case TITLE_DEBUG_MENU:
        if (alpha == 0.0f) {
            TitleDebugMenuCursor();
            TitleDebugMenuUpdate();
        }
        TitleDrawDebugMenu();
        break;
    case TITLE_LOAD:
        if (alpha == 0.0f) {
            CardPageUpdate();
        }
        if ((gTitleState & 0xF) != 3 && gTitleState != 6) {
            break;
        }
    case TITLE_LEAVING | TITLE_LOAD:
        TitleDrawLoadScreen();
        MenuBackgroundDraw();
        break;
    case TITLE_TO_LOAD:
        if (alpha == 1.0f) {
            gTitleFadeFrames++;
        } else {
            gTitleFadeFrames = 0;
            TitleDrawMenuItems();
        }
        if (gTitleFadeFrames >= 4) {
            CardScreenOpen();
            FadeBegin(0);
            gTitleState = TITLE_LOAD;
        }
        break;
    case TITLE_FROM_LOAD:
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
            gTitleState = TITLE_MENU;
        }
        break;
    case TITLE_WARN_NO_CARD:
        if (titlePad->pressed & PAD_START) {
            gTitleState = TITLE_LEAVING | TITLE_WARN_NO_CARD;
            gTitleFading = -1;
            FadeBegin(1);
        }
    case TITLE_LEAVING | TITLE_WARN_NO_CARD:
        TitleDrawCardWarning(0);
        break;
    case TITLE_WARN_NO_SAVE:
        if (titlePad->pressed & PAD_START) {
            gTitleState = TITLE_LEAVING | TITLE_WARN_NO_SAVE;
            gTitleFading = -1;
            FadeBegin(1);
        }
    case TITLE_LEAVING | TITLE_WARN_NO_SAVE:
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
    if (gTitleState == TITLE_PRESS_START && gTitleFading != -1) {
        time = ++gTitleIdleFrames;
        flags = sysDemoMode;
        if (!(flags & 1)) {
            if (time >= 0x384) {
                if (gTitleResult != 0) {
                    gTitleResult = (gTitleResult << 16) + PROGRAM_MOVIE;
                } else {
                    gTitleResult = PROGRAM_COPYLOGO;
                }
                gTitleFading = -1;
                FadeBegin(1);
            }
        } else if (time >= 0x258) {
            switch ((flags >> 16) & 1) {
            case 0:
                gTitleResult = NEXT_PROGRAM(PROGRAM_MOVIE, 2);
                break;
            case 1:
                gTitleResult = NEXT_PROGRAM(PROGRAM_MOVIE, 3);
                break;
            }
            gTitleFading = -1;
            FadeBegin(1);
            sysDemoMode ^= 0x10000;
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
                    gTitleState = TITLE_WARN_NO_CARD;
                    SoundStopAll();
                } else if (!(gTitleCardFlags & 0xFFFF00)) {
                    gTitleExitFrames = 0;
                    gTitleFading = 0;
                    TitleSetupCardWarning(1);
                    FadeBegin(0);
                    gTitleState = TITLE_WARN_NO_SAVE;
                    SoundStopAll();
                }
            }
            if ((u8)(gTitleState + 9) < 2) {
                (*(void (**)(u8 *))njReleaseTextureSlot)(titleTextTexList);
            }
            if (gTitleState == (TITLE_LEAVING | TITLE_LOAD)) {
                CardFreeGraphics();
            }
            if (gTitleState != TITLE_WARN_NO_CARD && gTitleState != TITLE_WARN_NO_SAVE) {
                SoundStopAll();
                return -1;
            }
        }
    }
    SoundUpdateSlots();
    return 0;
}
