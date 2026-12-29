/* Effects on the whole screen (src/battle/screen_fx.c). */
#ifndef BTL_SCREEN_FX_H
#define BTL_SCREEN_FX_H

#include "common.h"

extern void BtlScreenFxInit(void);
extern void BtlScreenFxRelease(void);
extern void BtlScreenFxStart(s32 mode);
extern void BtlScreenFxStop(void);
extern void BtlScreenFxDraw(void);

#endif
