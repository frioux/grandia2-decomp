/*
 * Fog, the screen's fades and dimming, and the screen saver.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "ninja.h"
#include "slots.h"
#include "field_map.h"
#include "field_pad.h"
#include "field_screen.h"
#include "field_wipe.h"

#pragma cc 991111-01
#define fabsf __builtin_fabsf

typedef struct {
    s32 level;
} FadeAlpha;

typedef union {
    s32 level;
    u8 bytes[4];
} FadeAlphaBytes;

extern ScreenFade gScreenDim;
extern ScreenFade gScreenFade;
extern ScreenFade gScreenFadeExtra;
extern s32 gFogColor;
extern f32 gFogNear;
extern f32 gFogFar;
extern f32 gFogTable[128];
extern s8 gDebugEnabled;
extern s32 gScreenIdleFrames;
extern u16 gMsgWindowFlags;
extern s32 MsgBlocksPlay(void);
extern s32 gFogOn;
extern s32 gFogDirty;
extern f32 gFogNearStep;
extern f32 gFogFarStep;
extern u8 *gSaveTimeOfDayPtr;
extern f32 D_0024971C;
extern void *gFieldWorkBuffer;
extern FadeAlpha gScreenFadeAlpha;
extern s32 D_0023B180;
extern s32 D_0023B25C;

void ScreenFadeDraw(ScreenFade *fade);

#define VEC_SUFFIX Fog
#include "field_vec_funcs.h"

ScreenFade *ScreenDimGet(void) {
    return &gScreenDim;
}

ScreenFade *ScreenFadeGetRecord(s32 number) {
    if (number == 0) {
        return &gScreenFade;
    }
    if (number == 1) {
        return &gScreenFadeExtra;
    }
    return NULL;
}

void FogInit(void) {
    njSetFogColor(gFogColor);
    (*(void (**)(f32 *, f32, f32)) njGenerateFogTable3Slot)(gFogTable, gFogNear, gFogFar);
    (*(void (**)(f32 *)) njSetFogTableSlot)(gFogTable);
    njFogEnable();
    gScreenFade.active = 1;
    gScreenFade.z = 1.25f;
    gScreenFade.rgb = 0;
    if (gDebugEnabled) {
        gScreenFade.level = 1.0f;
    } else {
        gScreenFade.level = 1.0f;
    }
    gScreenDim.active = 1;
    gScreenDim.z = 0.8f;
    gScreenDim.rgb = 0;
    gScreenDim.level = 0.0f;
}

void ScreenSaverUpdate(void) {
    ScreenFade *e;
    s32 input;
    gScreenIdleFrames++;
    input = gFieldPad->held | gFieldPad->stickY;
    if (input | (gFieldPad->triggerR | gFieldPad->triggerL) | gFieldPad->stickX) {
        gScreenIdleFrames = 0;
    }
    if ((MsgBlocksPlay() != 0) && (!(gMsgWindowFlags & 8))) {
        gScreenIdleFrames = 0;
    }
    if (gScreenIdleFrames >= 9000) {
        e = ScreenDimGet();
        e->active = 1;
        e->level += 0.01f;
        if (0.7f <= e->level) {
            e->level = 0.7f;
        }
    } else {
        e = ScreenDimGet();
        if (e->active == 1) {
            if (e->level == 0.0f) {
                e->active = 0;
            } else {
                e->level -= 0.02f;
                if (e->level <= 0.0f) {
                    e->level = 0.0f;
                }
            }
        }
    }
}

void ScreenFadeDrawAll(void) {
    if (gFogOn != 0) {
        njFogEnable();
    } else {
        njFogDisable();
    }
    if (gFogOn != 0) {
        njFogDisable();
    }
    ScreenFadeDraw(&gScreenFade);
    ScreenFadeDraw(&gScreenFadeExtra);
    ScreenFadeDraw(&gScreenDim);
    WipeUpdate();
    if (gFogOn != 0) {
        njFogEnable();
    }
}

void FogOn(void) {
    gFogOn = 1;
    gFogDirty = 1;
}

void FogOff(void) {
    gFogOn = 0;
}

s32 FogIsOn(void) {
    return gFogOn;
}

void FogApply(void) {
    s32 v = thFogDensityFromDepth(-gFogFar);

    njSetFogDensity(v);
    njSetFogColor(gFogColor);
    gFogDirty = 1;
}

void FogSetColor(s32 color) {
    gFogColor = color;
    njSetFogColor(color);
}

void FogGetColor(s32 *color) {
    *color = gFogColor;
}

void FogRestore(void) {
    if (gFogDirty != 0) {
        njSetFogColor(gFogColor);
        (*(void (**)(f32 *)) njSetFogTableSlot)(gFogTable);
        gFogDirty = 0;
    }
}

/*
 * Fog from nearAmount at distance near to farAmount at far: fills the table of
 * 128 amounts, whose distances shrink by a sixteenth of a power of two a step.
 */
void FogSetRange(f32 near, f32 nearAmount, f32 far, f32 farAmount) {
    s32 i;
    f32 inv;
    f32 step;
    f32 x;
    f32 dist;
    f32 amount;
    f32 range;
    f32 nearPart;

    gFogNear = near;
    gFogNearStep = nearAmount;
    gFogFar = far;
    gFogFarStep = farAmount;
    gFogDirty = 1;
    for (i = 127; i >= 0; i--) {
        gFogTable[i] = 0.0f;
    }
    inv = 1.0f / far;
    step = (*(f32 (**)(f32, f32)) powfSlot)(2.0f, 1.0f / 16.0f);
    range = fabsf(far - near);
    x = 1.0f;
    for (i = 0; i < 128; i++) {
        dist = 1.0f / (inv * x);
        if (dist < fabsf(near)) {
            break;
        }
        nearPart = (fabsf(far) - dist) / range * nearAmount;
        amount = (dist - fabsf(near)) / range * farAmount + nearPart;
        if (amount > 1.0f) {
            amount = 1.0f;
        }
        if (amount < nearAmount) {
            amount = nearAmount;
        }
        gFogTable[i] = amount;
        x *= step;
    }
    for (; i < 128; i++) {
        gFogTable[i] = nearAmount;
    }
    njSetFogDensity(thFogDensityFromDepth(-far));
}

void FogGetRange(f32 *near, f32 *nearAmount, f32 *far, f32 *farAmount) {
    *near = gFogNear;
    *nearAmount = gFogNearStep;
    *far = gFogFar;
    *farAmount = gFogFarStep;
}

void FogApplyPreset(void) {
    MapTimeSetting *setting;

    /* matching quirk: an integer sum, not &times[n], to get the operand order */
    setting = (MapTimeSetting *) (*gSaveTimeOfDayPtr * sizeof(MapTimeSetting) + (s32) FldCamConfigGet()->times);
    FogSetColor((s32) (setting->fogColor[2] * 255.0f) + ((s32) (setting->fogColor[1] * 255.0f) << 8) +
                ((s32) (setting->fogColor[0] * 255.0f) << 16));
    FogSetRange(setting->fogNear, setting->fogNearAmount, setting->fogFar, setting->fogFarAmount);
    FogOn();
}

/* sets a number that nothing reads; nothing calls it or the next */
void func_002224D8(void) {
    D_0024971C = 1.0f;
}

void func_002224F0(void) {
    D_0024971C = 0;
}

void FadeSet(s32 color, f32 level) {
    gScreenFade.rgb = color;
    gScreenFade.level = level;
}

void FadeGet(s32 *color, f32 *level) {
    *color = gScreenFade.rgb;
    *level = gScreenFade.level;
}

void ScreenFadeDraw(ScreenFade *fade) {
    NJS_POLYGON_VTX *v;
    s32 color;
    f32 z;

    if (fade->active == 0) {
        return;
    }
    v = gFieldWorkBuffer;
    if ((gScreenFadeAlpha.level = fade->level * 255.0f) == 0) {
        return;
    }
    if (gScreenFadeAlpha.level >= 0x100) {
        gScreenFadeAlpha.level = 0xFF;
    }
    z = 1.0f / fade->z;
    color = fade->rgb | (gScreenFadeAlpha.level << 24);
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = z;
    v[0].col = color;
    v[1].x = 0.0f;
    v[1].y = 480.0f;
    v[1].z = z;
    v[1].col = color;
    v[2].x = 640.0f;
    v[2].y = 0.0f;
    v[2].z = z;
    v[2].col = color;
    v[3].x = 640.0f;
    v[3].y = 480.0f;
    v[3].z = z;
    v[3].col = color;
    if (((FadeAlphaBytes *) &gScreenFadeAlpha)->level == 0xFF) {
        (*(void (**)(NJS_POLYGON_VTX *, s32, s32)) njDrawPolygonSlot)(v, 4, 0);
    } else {
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        (*(void (**)(NJS_POLYGON_VTX *, s32, s32)) njDrawPolygonSlot)(v, 4, 1);
    }
}

/* nothing calls it or reads what it sets */
s32 func_00222690(s32 value) {
    D_0023B180 = 100;
    D_0023B25C = value;
    return value + 4000;
}
