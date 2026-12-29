/* unpadded rodata */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x10];
    s32 pressed;
} Pad;

extern Pad *gLogoPad;
extern s16 gLogoTimer;
extern s32 gLogoStep;
extern s8 gLogoDrawArg;
extern s8 gLogoFading;
extern u32 D_0010AC98;
extern u16 gLogoHoldFrames;
extern s32 FadeUpdate(void);
extern void FadeStart(s8 state, f32 step);
extern void LogoDraw(s8 arg0);

s32 LogoUpdate(void) {
    s32 fade;
    s32 result;

    gLogoPad = (*(Pad * (**)(s32))padGetPeripheralSlot)(0);
    gLogoFading = fade = FadeUpdate();
    if ((gLogoPad->pressed & 8) && D_0010AC98 >= 0xF0) {
        gLogoTimer = 0;
        if ((s8)fade == 1) {
            gLogoFading = 0;
        }
    }
    switch (gLogoStep) {
    case 0:
        gLogoDrawArg = 0;
        FadeStart(1, 0.02f);
        gLogoStep++;
        break;
    case 1:
        if (gLogoFading == 0) {
            gLogoTimer = gLogoHoldFrames;
            gLogoStep++;
        }
        break;
    case 2:
        if (--gLogoTimer <= 0) {
            FadeStart(2, 0.02f);
            gLogoStep++;
        }
        break;
    case 3:
        if (gLogoFading == 0) {
            gLogoStep++;
        }
        break;
    case 4:
        gLogoStep = -1;
        break;
    }
    LogoDraw(gLogoDrawArg);
    result = 0;
    if (gLogoStep <= -1) {
        result = gLogoStep;
    }
    return result;
}
