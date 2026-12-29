#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[8];
    s32 held;
    u8 unkC[4];
    u32 pressed;
} Pad;

typedef struct {
    s8 state;
    u8 unk1[0xF];
} Status178F70;

typedef struct {
    u8 unk0[4];
} Fade178F70;

extern u32 D_00187A80;
extern s32 D_00187A8C;
extern u32 D_00187A90;
extern NJS_SPRITE D_00187A98;
extern s32 D_00187AF0;
extern Fade178F70 titleFade;
extern s8 gTitleFading;
extern u8 gTitleState;
extern s32 gTitleResult;
extern s32 D_00187C28;
extern Pad *titlePad;
extern u8 titleTextTexList[];
extern s32 D_0018EF80;

extern void TitlePrintDebugInfo(void);
extern void FadeGet(s32 *a, f32 *b);
extern void FadeBegin(s32 mode);
extern void FadeDraw(Fade178F70 *p);
extern void func_0017B2A0(void);
extern s32 func_0017B370(void);
extern void func_0017BFE0(void);
extern void TitleDrawLoadScreen(void);
extern void func_0017DE50(s32 player, u32 *mask);
extern void func_0017E098(s32 which);
extern void func_0017E230(s32 which);
extern void TitlePressStartUpdate(void);
extern void TitleDrawPrompt(void);
extern void TitleMenuSelectUpdate(void);
extern void TitleDrawMenuItems(void);
extern void TitleDebugMenuUpdate(void);
extern void TitleDrawDebugMenu(void);
extern void func_00182658(void);
extern void func_001828E0(void);
extern void func_00183760(void);
extern s32 func_001843A0(s32 handle, s32 sound);
extern s32 func_00184410(s32 handle, s32 volume, s32 time);
extern void func_001845C0(void);
extern s8 func_001852E8(void);

#define DRAW_SPRITE(s, n, pri) njDrawSprite2D(s, n, pri, 0x21)

s32 TitleMenuUpdate(void) {
    Status178F70 status;
    s32 kind;
    f32 fade;
    Pad *pad;
    u32 flags;
    u32 time;

    (*(void (**)(s32))njTextureFilterModeSlot)(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    if (func_001852E8() != 0) {
        TitlePrintDebugInfo();
    }
    (*(void (**)(s32, Status178F70 *))sdGetStatusSlot)(D_00187AF0, &status);
    if (status.state == 2) {
        func_001843A0(D_00187AF0, 0x6BC);
        func_00184410(D_00187AF0, 0xFF, 0);
    }
    titlePad = padGetPeripheral(1);
    if (func_001852E8() != 0) {
        pad = pdGetPeripheral(6);
    }
    if (func_001852E8() != 0 && (pad->held & 0x202) && (pad->pressed & 8)) {
        D_00187C28 = ~D_00187C28 & 1;
    }
    if (titlePad->pressed != 0) {
        D_00187A80 = 0;
    }
    FadeDraw(&titleFade);
    FadeGet(&kind, &fade);
    switch (gTitleState) {
    case 0x0:
        if (fade == 0.0f) {
            TitlePressStartUpdate();
        }
    case 0xF0:
        TitleDrawPrompt();
        break;
    case 0x1:
        if (fade == 0.0f) {
            TitleMenuSelectUpdate();
        }
    case 0xF1:
        TitleDrawMenuItems();
        break;
    case 0x2:
        if (fade == 0.0f) {
            func_00182658();
            TitleDebugMenuUpdate();
        }
        TitleDrawDebugMenu();
        break;
    case 0x3:
        if (fade == 0.0f) {
            func_0017BFE0();
        }
        if ((gTitleState & 0xF) != 3 && gTitleState != 6) {
            break;
        }
    case 0xF3:
        TitleDrawLoadScreen();
        func_001828E0();
        break;
    case 0x5:
        if (fade == 1.0f) {
            D_0018EF80++;
        } else {
            D_0018EF80 = 0;
            TitleDrawMenuItems();
        }
        if (D_0018EF80 >= 4) {
            func_0017B2A0();
            FadeBegin(0);
            gTitleState = 3;
        }
        break;
    case 0x6:
        if (fade == 1.0f) {
            D_0018EF80++;
        } else {
            D_0018EF80 = 0;
            TitleDrawLoadScreen();
            func_001828E0();
        }
        if (D_0018EF80 >= 4) {
            func_0017B370();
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
        func_0017E230(0);
        break;
    case 0x8:
        if (titlePad->pressed & 8) {
            gTitleState = 0xF8;
            gTitleFading = -1;
            FadeBegin(1);
        }
    case 0xF8:
        func_0017E230(1);
        break;
    }
    if ((gTitleState & 0xF) != 3 && gTitleState != 4 && (gTitleState & 0xF) < 6) {
        D_00187A98.p.x = 0.0f;
        D_00187A98.p.y = 0.0f;
        DRAW_SPRITE(&D_00187A98, 0, -32.0f);
        D_00187A98.p.x = 95.0f;
        D_00187A98.p.y = 384.0f;
        DRAW_SPRITE(&D_00187A98, 1, -16.0f);
        D_00187A98.p.x = 163.0f;
        D_00187A98.p.y = 416.0f;
        DRAW_SPRITE(&D_00187A98, 0xD, -16.0f);
    }
    if (gTitleState == 0 && gTitleFading != -1) {
        time = ++D_00187A80;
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
        if (++D_00187A8C >= 0x1E) {
            if ((u8)(gTitleState + 0x10) < 2) {
                func_0017DE50(0xFF, &D_00187A90);
                if (!(D_00187A90 & 0xFF)) {
                    D_00187A8C = 0;
                    gTitleFading = 0;
                    func_0017E098(0);
                    FadeBegin(0);
                    gTitleState = 7;
                    func_001845C0();
                } else if (!(D_00187A90 & 0xFFFF00)) {
                    D_00187A8C = 0;
                    gTitleFading = 0;
                    func_0017E098(1);
                    FadeBegin(0);
                    gTitleState = 8;
                    func_001845C0();
                }
            }
            if ((u8)(gTitleState + 9) < 2) {
                (*(void (**)(u8 *))njReleaseTextureSlot)(titleTextTexList);
            }
            if (gTitleState == 0xF3) {
                func_0017B370();
            }
            if (gTitleState != 7 && gTitleState != 8) {
                func_001845C0();
                return -1;
            }
        }
    }
    func_00183760();
    return 0;
}
