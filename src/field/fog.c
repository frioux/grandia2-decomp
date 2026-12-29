/*
 * Fog, the screen's fades and dimming, and the screen saver.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_pad.h"

#pragma cc 991111-01
#define fabsf __builtin_fabsf

typedef struct {
    u8 pad0[0x58];
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
} S222438_temp_s0;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} FadeVertex;

/* a colour laid over the whole screen, at a strength of 0 to 1 */
typedef struct {
    s32 active;
    f32 level;
    f32 z;
    s32 rgb;
} ScreenFade;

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
extern void WipeUpdate(void);
extern s32 gFogDirty;
extern f32 gFogNearStep;
extern f32 gFogFarStep;
extern u8 * gSaveTimeOfDayPtr;
extern u8 * FldCamConfigGet(void);
extern f32 D_0024971C;
extern FadeVertex *gFieldWorkBuffer;
extern FadeAlpha gScreenFadeAlpha;
extern s32 gFldRainWorkCount;
extern s32 gFldRainWork;

void ScreenFadeDraw(ScreenFade *fade);

#define VEC_SUFFIX Fog
#include "field_vec_funcs.h"

ScreenFade *ScreenDimGet(void) {
    return &gScreenDim;
}

ScreenFade *ScreenFadeGetRecord(s32 arg0) {
    if (arg0 == 0) {
        return &gScreenFade;
    }
    if (arg0 == 1) {
        return &gScreenFadeExtra;
    }
    return 0;
}

void FogInit(void) {
    njSetFogColor(gFogColor);
    (*((void (**)(f32 *, f32, f32)) njGenerateFogTable3Slot))(gFogTable, gFogNear, gFogFar);
    (*((void (**)(f32 *)) njSetFogTableSlot))(gFogTable);
    njFogEnable();
    gScreenFade.active = 1;
    gScreenFade.z = 1.25f;
    gScreenFade.rgb = 0;
    {
        if (gDebugEnabled) {
            gScreenFade.level = 1.0f;
        } else {
            gScreenFade.level = 1.0f;
        }
    }
    gScreenDim.active = (float) 1;
    gScreenDim.z = 0.8f;
    gScreenDim.rgb = 0;
    gScreenDim.level = 0.0f;
    if (gDebugEnabled) {
    }
}

void ScreenSaverUpdate(void) {
    ScreenFade *e;
    int new_var; /* matching quirk */
    gScreenIdleFrames++;
    new_var = gFieldPad->held;
    new_var = gFieldPad->stickY | new_var;
    if ((new_var | (gFieldPad->triggerR | gFieldPad->triggerL)) | gFieldPad->stickX) {
        if (gFieldPad->stickY) {
            gScreenIdleFrames = 0;
        } else {
            gScreenIdleFrames = 0;
        }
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

void FogSetColor(s32 arg0) {
    gFogColor = arg0;
    njSetFogColor(arg0);
}

void FogGetColor(s32 *arg0) {
    *arg0 = gFogColor;
}

void FogRestore(void) {
    if (gFogDirty != 0) {
        njSetFogColor(gFogColor);
        (*(void (**)(f32 *)) njSetFogTableSlot)(gFogTable);
        gFogDirty = 0;
    }
}

/*
 * Fog from amount `lo` at distance `near` to `hi` at `far`: fills the table of
 * 128 amounts, whose distances shrink by a sixteenth of a power of two a step.
 */
void FogSetRange(f32 near, f32 lo, f32 far, f32 hi) {
    s32 i;
    f32 inv;
    f32 step;
    f32 x;
    f32 dist;
    f32 amount;
    f32 range;
    f32 loPart;

    gFogNear = near;
    gFogNearStep = lo;
    gFogFar = far;
    gFogFarStep = hi;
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
        loPart = (fabsf(far) - dist) / range * lo;
        amount = (dist - fabsf(near)) / range * hi + loPart;
        if (amount > 1.0f) {
            amount = 1.0f;
        }
        if (amount < lo) {
            amount = lo;
        }
        gFogTable[i] = amount;
        x *= step;
    }
    for (; i < 128; i++) {
        gFogTable[i] = lo;
    }
    njSetFogDensity(thFogDensityFromDepth(-far));
}

void FogGetRange(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg0 = gFogNear;
    *arg1 = gFogNearStep;
    *arg2 = gFogFar;
    *arg3 = gFogFarStep;
}

void FogApplyPreset(void) {
    S222438_temp_s0 *temp_s0;
    temp_s0 = (*gSaveTimeOfDayPtr * 0x74) + (*(s32 *)((u8 *)(FldCamConfigGet()) + 0x4C));
    FogSetColor((s32) ((temp_s0->unk60) * 255.0f) + ((s32) ((temp_s0->unk5C) * 255.0f) << 8) + ((s32) ((temp_s0->unk58) * 255.0f) << 0x10));
    FogSetRange((temp_s0->unk64), (temp_s0->unk6C), (temp_s0->unk68), (temp_s0->unk70));
    FogOn();
}

void func_002224D8(void) {
    D_0024971C = 1.0f;
}

void func_002224F0(void) {
    D_0024971C = 0;
}

void FadeSet(s32 color, f32 rate) {
    gScreenFade.rgb = color;
    gScreenFade.level = rate;
}

void FadeGet(s32 *color, f32 *rate) {

    *color = gScreenFade.rgb;
    *rate = gScreenFade.level;
}

void ScreenFadeDraw(ScreenFade *fade) {
    FadeVertex *v;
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
    v[0].color = color;
    v[1].x = 0.0f;
    v[1].y = 480.0f;
    v[1].z = z;
    v[1].color = color;
    v[2].x = 640.0f;
    v[2].y = 0.0f;
    v[2].z = z;
    v[2].color = color;
    v[3].x = 640.0f;
    v[3].y = 480.0f;
    v[3].z = z;
    v[3].color = color;
    if (((FadeAlphaBytes *) &gScreenFadeAlpha)->level == 0xFF) {
        (*(void (**)(FadeVertex *, s32, s32)) njDrawPolygonSlot)(v, 4, 0);
    } else {
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        (*(void (**)(FadeVertex *, s32, s32)) njDrawPolygonSlot)(v, 4, 1);
    }
}

s32 FldRainWorkInit(s32 arg0) {
    gFldRainWorkCount = 0x64;
    gFldRainWork = arg0;
    return arg0 + 0xFA0;
}
