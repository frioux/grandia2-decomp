/* The field's fog and the colours laid over its picture (src/field/fog.c). */
#ifndef FIELD_SCREEN_H
#define FIELD_SCREEN_H

#include "common.h"

/* a colour laid over the whole screen, at a strength of 0 to 1 */
typedef struct {
    s32 active;
    f32 level;
    f32 z;
    s32 rgb;
} ScreenFade;

extern ScreenFade *ScreenDimGet(void);
extern ScreenFade *ScreenFadeGetRecord(s32 number); /* 0 the fade, 1 the extra one */
extern void FadeSet(s32 color, f32 level);
extern void FadeGet(s32 *color, f32 *level);

extern void FogOn(void);
extern void FogOff(void);
extern s32 FogIsOn(void);
extern void FogSetColor(s32 color);
extern void FogGetColor(s32 *color);
/* the fog is nearAmount at near and farAmount at far */
extern void FogSetRange(f32 near, f32 nearAmount, f32 far, f32 farAmount);
extern void FogGetRange(f32 *near, f32 *nearAmount, f32 *far, f32 *farAmount);

#endif
