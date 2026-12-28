/* Parked: score 120. Draws the point trails; the loop set-up order differs. */
#include "common.h"
#include "battle.h"
#include "slots.h"

extern s32 *D_0016F278[16];
extern void func_0012FF00(s32 *);
extern void func_00130658(void);

#define mSetBlend(a, b) njColorBlendingMode(a, b)
#define mDrawBegin(a) (*(void (**)(s32))njDrawPolygon3DExStartSlot)(a)
#define mDrawEnd() (*(void (**)(void))njDrawPolygon3DExEndSlot)()

/* Draws the point trails. */
void func_00130E40(void) {
    s32 **trail = D_0016F278;
    s32 i;

    for (i = 15; i >= 0; i--, trail++) {
        if ((*trail) != NULL) {
            if ((*trail)[6] == 0) {
                mSetBlend(0, 8);
                mSetBlend(1, 0xA);
            } else {
                mSetBlend(0, 8);
                mSetBlend(1, 6);
            }
            mDrawBegin(1);
            func_0012FF00((*trail));
            mDrawEnd();
        }
    }
    mSetBlend(0, 8);
    mSetBlend(1, 0xA);
    mDrawBegin(1);
    func_00130658();
    mDrawEnd();
    mSetBlend(0, 8);
    mSetBlend(1, 6);
}
