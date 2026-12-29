#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[2];
    s16 stickX;
    s16 stickY;
    u32 unk20[5];
} Pad00128328;

typedef struct {
    s32 mode;               /* +0x0 */
    u8 pad4[0x10];
    f32 eyeX, eyeY, eyeZ;   /* +0x14 */
    f32 atX, atY, atZ;      /* +0x20 */
    s32 rx, ry, rz;         /* +0x2C */
    f32 distance;           /* +0x38 */
    s32 lens;               /* +0x3C */
    f32 unk40;
} View00128328;

extern volatile u32 btlFlags;
extern Pad00128328 btlPads[];
extern s32 btlDebugCursor;
extern s32 btlDebugColumn;
extern View00128328 btlCameraShot;
extern s32 btlCameraViewLens;
extern s32 btlFogTable[];
extern f32 btlFogNear;
extern f32 btlFogFar;
extern s32 btlFogPending;
extern void *btlCameraProc;
extern f32 BtlCamFovScale(void);
extern void BtlCamProcMotion(void);
extern void DbgBtlPrintCursor(s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)
#define COLOUR ((s32 (*)(u32)) *(s32 *)njPrintColorSlot)
#define STICK_ANGLE ((s32)(atan2f(btlPads[1].stickY, btlPads[1].stickX) * 65536.0 / 6.283184))
#define STICK_LENGTH njSqrt(btlPads[1].stickY * btlPads[1].stickY + btlPads[1].stickX * btlPads[1].stickX)

/* The debug menu's camera page. */
void DbgBtlCameraPage(void) {
    s32 speed;
    f32 step;
    f32 s;
    f32 c;

    switch (btlCameraShot.mode & ~0xFFF) {
    case 0:
        btlDebugColumn = 0;
        break;
    case 0x1000:
        btlDebugColumn = 1;
        break;
    case 0x2000:
        btlDebugColumn = 2;
        break;
    }
    speed = (btlFlags & 0x200000) ? 2 : 1;
    if (btlPads[1].held & 0x200) {
        if (btlPads[1].held & 0x20000) {
            btlCameraShot.rx += speed << 7;
        } else if (btlPads[1].held & 0x10000) {
            btlCameraShot.rx -= speed << 7;
        }
        if (btlPads[1].held & 0x40) {
            btlCameraShot.rz += speed << 7;
        } else if (btlPads[1].held & 0x80) {
            btlCameraShot.rz -= speed << 7;
        }
        if (btlPads[1].held & 0x10) {
            btlCameraShot.eyeY += speed * 5.0f;
            btlCameraShot.atY += speed * 5.0f;
        } else if (btlPads[1].held & 0x20) {
            btlCameraShot.eyeY -= speed * 5.0f;
            btlCameraShot.atY -= speed * 5.0f;
        }
        s = njSin(STICK_ANGLE - btlCameraShot.ry);
        c = njCos(STICK_ANGLE - btlCameraShot.ry);
        btlCameraShot.eyeX -= STICK_LENGTH * speed * c * 0.0625f;
        btlCameraShot.eyeZ -= STICK_LENGTH * speed * s * 0.0625f;
        btlCameraShot.atX -= STICK_LENGTH * speed * c * 0.0625f;
        btlCameraShot.atZ -= STICK_LENGTH * speed * s * 0.0625f;
    } else if (btlPads[1].held & 4) {
        if (btlFlags & 0x10000) {
            if (btlPads[1].held & 0x20) {
                btlCameraShot.lens += speed << 7;
            } else if (btlPads[1].held & 0x10) {
                btlCameraShot.lens -= speed << 7;
            }
            btlCameraViewLens = btlCameraShot.lens;
            btlCameraShot.unk40 = BtlCamFovScale();
            njGenerateFogTable3(btlFogTable, btlFogNear * BtlCamFovScale(), btlFogFar - btlCameraShot.distance + btlCameraShot.distance * BtlCamFovScale());
            btlFogPending = 1;
        }
    } else {
        if (btlPads[1].held & 0x20000) {
            btlCameraShot.ry += speed << 7;
        } else if (btlPads[1].held & 0x10000) {
            btlCameraShot.ry -= speed << 7;
        }
        if (btlFlags & 0x10000) {
            if (btlPads[1].held & 0x20) {
                btlCameraShot.distance += speed * 10.0f;
            } else if (btlPads[1].held & 0x10) {
                btlCameraShot.distance -= speed * 10.0f;
            }
        }
    }
    if (!(btlFlags & 0x10000)) {
        if (btlPads[1].pressed & 0x10) {
            if (--btlDebugCursor < 0) {
                btlDebugCursor = 11;
            }
        } else if (btlPads[1].pressed & 0x20) {
            if (++btlDebugCursor >= 12) {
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
                    if (--btlDebugColumn < 0) {
                        btlDebugColumn = 2;
                    }
                } else {
                    if (++btlDebugColumn >= 3) {
                        btlDebugColumn = 0;
                    }
                }
                break;
            case 1:
                btlCameraShot.eyeX += step * 10.0f;
                break;
            case 2:
                btlCameraShot.eyeY += step * 10.0f;
                break;
            case 3:
                btlCameraShot.eyeZ += step * 10.0f;
                break;
            case 4:
                btlCameraShot.atX += step * 10.0f;
                break;
            case 5:
                btlCameraShot.atY += step * 10.0f;
                break;
            case 6:
                btlCameraShot.atZ += step * 10.0f;
                break;
            case 7:
                btlCameraShot.rx += step * 256.0f;
                break;
            case 8:
                btlCameraShot.ry += step * 256.0f;
                break;
            case 9:
                btlCameraShot.rz += step * 256.0f;
                break;
            case 10:
                btlCameraShot.distance += step * 10.0f;
                break;
            case 11:
                btlCameraShot.lens += step * 256.0f;
                btlCameraViewLens = btlCameraShot.lens;
                btlCameraShot.unk40 = BtlCamFovScale();
                njGenerateFogTable3(btlFogTable, btlFogNear * BtlCamFovScale(), btlFogFar - btlCameraShot.distance + btlCameraShot.distance * BtlCamFovScale());
                btlFogPending = 1;
                break;
            }
        }
        PRINT(0x10007, STR_00167A60);
        if (btlDebugCursor < 7) {
            DbgBtlPrintCursor(2, btlDebugCursor + 9);
        } else {
            DbgBtlPrintCursor(0x16, btlDebugCursor + 3);
        }
        if (btlDebugColumn == 1) {
            PRINT(0x30009, STR_00167A70);
            COLOUR(0xFF808080);
        } else {
            COLOUR(0xFFC0C0C0);
        }
        PRINT(0x3000A, STR_00167A80, btlCameraShot.eyeX);
        PRINT(0x3000B, STR_00167A90, btlCameraShot.eyeY);
        ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000C, STR_00167AA0, btlCameraShot.eyeZ);
        if (btlDebugColumn == 0) {
            PRINT(0x30009, STR_00167AB0);
            COLOUR(0xFF808080);
        } else {
            COLOUR(0xFFC0C0C0);
        }
        PRINT(0x3000D, STR_00167AC0, btlCameraShot.atX);
        PRINT(0x3000E, STR_00167A90, btlCameraShot.atY);
        PRINT(0x3000F, STR_00167AA0, btlCameraShot.atZ);
        if (btlDebugColumn == 2) {
            PRINT(0x30009, STR_00167AD0);
            COLOUR(0xFF808080);
        } else {
            COLOUR(0xFFC0C0C0);
        }
        PRINT(0x17000A, STR_00167AE0, btlCameraShot.rx & 0xFFFFF);
        PRINT(0x17000B, STR_00167AF0, btlCameraShot.ry & 0xFFFFF);
        PRINT(0x17000D, STR_00167B00, btlCameraShot.distance);
        COLOUR(0xFFC0C0C0);
        PRINT(0x17000C, STR_00167B10, btlCameraShot.rz & 0xFFFFF);
        ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x17000E, STR_00167B20, btlCameraShot.lens);
        if (btlCameraProc == BtlCamProcMotion) {
            PRINT(0x30010, STR_00167B30);
            PRINT(0x30011, STR_00167B40, (*(f32 **)0x1020A4)[0], (*(f32 **)0x1020A4)[1], (*(f32 **)0x1020A4)[2]);
        }
    }
    switch (btlDebugColumn) {
    case 0:
        btlCameraShot.mode = btlCameraShot.mode & 0xFFF;
        break;
    case 1:
        btlCameraShot.mode = (btlCameraShot.mode & 0xFFF) | 0x1000;
        break;
    case 2:
        btlCameraShot.mode = (btlCameraShot.mode & 0xFFF) | 0x2000;
        break;
    }
}
