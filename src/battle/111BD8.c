#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[2];
    s16 stickX;             /* +0x1C */
    s16 stickY;             /* +0x1E */
    u32 unk20[5];
} Pad00111BD8;
extern volatile u32 btlFlags;
extern Pad00111BD8 btlPads[];
extern s32 btlDebugItem;
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern char dbgCharMenuTitleText[];
extern char dbgCharMenuLine1Text[];
extern char dbgCharMenuLine2Text[];
extern char dbgCharMenuLine3Text[];
extern void DbgBtlCharWorkPage(void);
extern void DbgBtlCharParamPage(void);
extern void DbgBtlParTestPage(void);
extern void DbgBtlPrintCursor(s32, s32);

void DbgBtlCharMenu(void) {
    switch (((s32) btlFlags) & 0xFFF0) {
        case 0x1210:
            DbgBtlCharWorkPage();
            return;
        case 0x1220:
            DbgBtlCharParamPage();
            return;
        case 0x1230:
            DbgBtlParTestPage();
            return;
    }
    if (btlPads[1].pressed & 0x10) {
        if ((--btlDebugCursor) < 0) {
            btlDebugCursor = 2;
        }
    } else
        if (btlPads[1].pressed & 0x20) {
        if ((++btlDebugCursor) >= 3) {
            btlDebugCursor = 0;
        }
    }
    if (btlPads[1].pressed & 4) {
        switch (btlDebugCursor) {
            case 0:
                btlDebugItem = 0;
                btlDebugUnit = 0;
                btlFlags |= 0x1210;
                btlDebugCursor = 0;
                break;
            case 1:
                btlDebugItem = 0;
                btlDebugUnit = 0;
                btlFlags |= 0x1220;
                btlDebugCursor = 0;
                break;
            case 2:
                btlDebugItem = 0;
                btlDebugUnit = 0;
                btlFlags |= 0x1230;
                btlDebugCursor = 0;
                break;
        }
    }
    (*((s32 (**)(s32, const char *, ...)) njPrintSlot))(0x10007, dbgCharMenuTitleText);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    (*((s32 (**)(s32, const char *, ...)) njPrintSlot))(0x30009, dbgCharMenuLine1Text);
    (*((s32 (**)(s32, const char *, ...)) njPrintSlot))(0x3000A, dbgCharMenuLine2Text);
    njPrint(0x3000B, dbgCharMenuLine3Text);
}

typedef struct {
    u8 pad0[0x48];
    s32 state;              /* +0x48 */
    u8 pad4C[4];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    u8 pad5C[4];
    s32 unk60;
    u8 pad64[0xC];
    f32 unk70;
    s32 unk74;
    u8 pad78[8];
    f32 x, y, z;            /* +0x80 */
    u8 pad8C[0x34];
    s32 unkC0;
    u8 padC4[4];
    f32 unkC8;
    u8 padCC[4];
    f32 unkD0;
    u8 padD4[4];
    s32 unkD8;
    u8 padDC[0x178];
} Unit00111DE8;

typedef struct {
    u8 pad0[0x30];
    s32 angle;              /* +0x30 */
} Camera00111DE8;

extern Unit00111DE8 btlUnits[];
extern Camera00111DE8 btlCameraShot;
extern s32 btlActingUnit;
extern char dbgCharWorkPageTitleText[];
extern char dbgCharWorkPageDebugUnitText[];
extern char dbgCharWorkPageXText[];
extern char dbgCharWorkPageYText[];
extern char dbgCharWorkPageZText[];
extern char dbgCharWorkPageUnk70Text[];
extern char dbgCharWorkPageStateText[];
extern char dbgCharWorkPageUnk74Text[];
extern char dbgCharWorkPageUnk50Text[];
extern char dbgCharWorkPageUnk60Text[];
extern char dbgCharWorkPageUnkC0Text[];
extern char dbgCharWorkPageUnk58Text[];
extern char dbgCharWorkPageActingUnitText[];

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)
#define STICK_ANGLE ((s32)(atan2f(btlPads[1].stickY, btlPads[1].stickX) * 65536.0 / 6.283184))
#define STICK_LENGTH njSqrt(btlPads[1].stickY * btlPads[1].stickY + btlPads[1].stickX * btlPads[1].stickX)

/* The debug menu's page for moving the units about. */
void DbgBtlCharWorkPage(void) {
    Unit00111DE8 *unit;
    f32 step;
    f32 sine;
    f32 cosine;

    unit = &btlUnits[btlDebugUnit];
    if (btlPads[1].held & 0x200) {
        sine = njSin(STICK_ANGLE - btlCameraShot.angle);
        cosine = njCos(STICK_ANGLE - btlCameraShot.angle);
        unit->x -= STICK_LENGTH * cosine * 0.0625f;
        unit->z -= STICK_LENGTH * sine * 0.0625f;
    }
    if (btlPads[1].pressed & 0x10) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 4;
        }
    } else if (btlPads[1].pressed & 0x20) {
        if (++btlDebugCursor >= 5) {
            btlDebugCursor = 0;
        }
    } else if (btlPads[1].pressed & 0xC0) {
        step = 1.0f;
        if (btlPads[1].held & 4) {
            step = 10.0f;
        }
        if (btlPads[1].pressed & 0x40) {
            step = -step;
        }
        switch (btlDebugCursor) {
        case 0:
            if (step < 0.0f) {
                if (--btlDebugUnit < 0) {
                    btlDebugUnit = 11;
                }
            } else {
                if (++btlDebugUnit >= 12) {
                    btlDebugUnit = 0;
                }
            }
            unit = &btlUnits[btlDebugUnit];
            break;
        case 1:
            unit->x += step * 10.0f;
            break;
        case 2:
            unit->y += step * 10.0f;
            break;
        case 3:
            unit->z += step * 10.0f;
            break;
        case 4:
            unit->unk70 += step * 10.0f;
            break;
        }
    }
    PRINT(0x10007, dbgCharWorkPageTitleText);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    PRINT(0x30009, dbgCharWorkPageDebugUnitText, btlDebugUnit);
    PRINT(0x3000A, dbgCharWorkPageXText, unit->x);
    PRINT(0x3000B, dbgCharWorkPageYText, unit->y);
    PRINT(0x3000C, dbgCharWorkPageZText, unit->z);
    PRINT(0x3000D, dbgCharWorkPageUnk70Text, unit->unk70);
    PRINT(0x3000F, dbgCharWorkPageStateText, unit->state);
    PRINT(0x30010, dbgCharWorkPageUnk74Text, unit->unk74);
    PRINT(0x30011, dbgCharWorkPageUnk50Text, unit->unk50, unit->unk54);
    PRINT(0x170011, dbgCharWorkPageUnk60Text, unit->unk60);
    PRINT(0x30012, dbgCharWorkPageUnkC0Text, unit->unkC0, unit->unkC8, unit->unkD0, unit->unkD8);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x30013, dbgCharWorkPageUnk58Text, unit->unk58);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170013, dbgCharWorkPageActingUnitText, btlActingUnit);
}
