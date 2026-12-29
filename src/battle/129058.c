#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x70];
    f32 radius;
    u8 pad74[0xC];
    f32 x;
    f32 y;
    f32 z;
} Unk129058;

/* The disc keeps this constant at 0x167B90. */

void BtlUnitMoveClamped(Unk129058 *p, f32 dx, f32 dz) {
    f32 x = p->x + dx;
    f32 z = p->z + dz;
    f32 over;
    s32 angle;

    p->x = x;
    p->z = z;
    over = njSqrt(x * x + z * z) + p->radius - 900.0f;
    if (over > 0.0f) {
        angle = (s32)(atan2f(p->x, p->z) * 65536.0 / 6.283184);
        p->x -= njSin(angle) * over;
        p->z -= njCos(angle) * over;
    }
}

extern u32 btlDebugPadPressed;
extern volatile u32 btlFlags;
extern s32 btlDebugCursor;
extern char dbgFieldPageTitleText[], dbgFieldPageLine1Text[], dbgFieldPageLine2Text[], dbgFieldPageLine3Text[];
extern void DbgBtlPrintCursor(s32, s32);

void DbgBtlFieldPage(void) {
    if (btlDebugPadPressed & 0xC0) {
        btlFlags ^= 0x80000;
    }
    (*((void (**)(s32, char *)) njPrintSlot))(0x10007, dbgFieldPageTitleText);
    DbgBtlPrintCursor(2, btlDebugCursor + 9);
    (*((void (**)(s32, char *)) njPrintSlot))(0x40009, dbgFieldPageLine1Text);
    (*((s32 (**)(s32, char *)) njPrintSlot))(0x90009, (btlFlags & 0x80000) ? (dbgFieldPageLine2Text) : (dbgFieldPageLine3Text));
}
