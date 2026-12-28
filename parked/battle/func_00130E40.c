/* Parked: score 120. Draws the point trails; the loop set-up order differs. */
#include "common.h"
#include "battle.h"

extern s32 *D_0016F278[16];
extern void func_0012FF00(s32 *);
extern void func_00130658(void);

#define mSetBlend(a, b) ((void (*)(s32, s32)) *(s32 *)0x100588)(a, b)
#define mDrawBegin(a) ((void (*)(s32)) *(s32 *)0x1005FC)(a)
#define mDrawEnd() ((void (*)(void)) *(s32 *)0x1005F4)()

/* Draws the point trails. */
void func_00130E40(void) {
//{
    s32 **trail = D_0016F278;
    s32 i;

    for (i = 15; i >= 0; i--, trail++) {
//|
    s32 i = 15;
    s32 **trail = D_0016F278;

    for (; i >= 0; i--, trail++) {
//|
    s32 i;
    s32 **trail;

    for (i = 15, trail = D_0016F278; i >= 0; i--, trail++) {
//|
    s32 i;
    s32 **trail;

    for (trail = D_0016F278, i = 15; i >= 0; i--, trail++) {
//}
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
