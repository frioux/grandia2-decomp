#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

extern s32 *fxTraceStrips[16];
extern void FxTraceStripDraw(s32 *);
extern void PointTrailsDraw(void);

#define mSetBlend(a, b) njColorBlendingMode(a, b)
#define mDrawBegin(a) (*(void (**)(s32))njDrawPolygon3DExStartSlot)(a)
#define mDrawEnd() (*(void (**)(void))njDrawPolygon3DExEndSlot)()

/* Draws the point trails. */
void FxTraceDraw(void) {
    s32 **trail = fxTraceStrips;
    s32 i;

    for (i = 0; i < 16; i++, trail++) {
        if ((*trail) != NULL) {
            if ((*trail)[6] == 0) {
                mSetBlend(0, 8);
                mSetBlend(1, 0xA);
            } else {
                mSetBlend(0, 8);
                mSetBlend(1, 6);
            }
            mDrawBegin(1);
            FxTraceStripDraw((*trail));
            mDrawEnd();
        }
    }
    mSetBlend(0, 8);
    mSetBlend(1, 0xA);
    mDrawBegin(1);
    PointTrailsDraw();
    mDrawEnd();
    mSetBlend(0, 8);
    mSetBlend(1, 6);
}
