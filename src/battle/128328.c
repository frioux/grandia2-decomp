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

extern volatile u32 D_00108040;
extern Pad00128328 D_00161808[];
extern s32 D_00164B2C;
extern s32 D_00164B38;
extern View00128328 btlCameraShot;
extern s32 D_00165754;
extern s32 D_001618A0[];
extern f32 D_00161AA4;
extern f32 D_00161AA8;
extern s32 D_0016189C;
extern void *D_0016D770;
extern f32 func_00125A78(void);
extern void func_00125DE0(void);
extern void func_0010E350(s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)
#define COLOUR ((s32 (*)(u32)) *(s32 *)njPrintColorSlot)
#define STICK_ANGLE ((s32)(atan2f(D_00161808[1].stickY, D_00161808[1].stickX) * 65536.0 / 6.283184))
#define STICK_LENGTH njSqrt(D_00161808[1].stickY * D_00161808[1].stickY + D_00161808[1].stickX * D_00161808[1].stickX)

/* The debug menu's camera page. */
void func_00128328(void) {
    s32 speed;
    f32 step;
    f32 s;
    f32 c;

    switch (btlCameraShot.mode & ~0xFFF) {
    case 0:
        D_00164B38 = 0;
        break;
    case 0x1000:
        D_00164B38 = 1;
        break;
    case 0x2000:
        D_00164B38 = 2;
        break;
    }
    speed = (D_00108040 & 0x200000) ? 2 : 1;
    if (D_00161808[1].held & 0x200) {
        if (D_00161808[1].held & 0x20000) {
            btlCameraShot.rx += speed << 7;
        } else if (D_00161808[1].held & 0x10000) {
            btlCameraShot.rx -= speed << 7;
        }
        if (D_00161808[1].held & 0x40) {
            btlCameraShot.rz += speed << 7;
        } else if (D_00161808[1].held & 0x80) {
            btlCameraShot.rz -= speed << 7;
        }
        if (D_00161808[1].held & 0x10) {
            btlCameraShot.eyeY += speed * 5.0f;
            btlCameraShot.atY += speed * 5.0f;
        } else if (D_00161808[1].held & 0x20) {
            btlCameraShot.eyeY -= speed * 5.0f;
            btlCameraShot.atY -= speed * 5.0f;
        }
        s = njSin(STICK_ANGLE - btlCameraShot.ry);
        c = njCos(STICK_ANGLE - btlCameraShot.ry);
        btlCameraShot.eyeX -= STICK_LENGTH * speed * c * 0.0625f;
        btlCameraShot.eyeZ -= STICK_LENGTH * speed * s * 0.0625f;
        btlCameraShot.atX -= STICK_LENGTH * speed * c * 0.0625f;
        btlCameraShot.atZ -= STICK_LENGTH * speed * s * 0.0625f;
    } else if (D_00161808[1].held & 4) {
        if (D_00108040 & 0x10000) {
            if (D_00161808[1].held & 0x20) {
                btlCameraShot.lens += speed << 7;
            } else if (D_00161808[1].held & 0x10) {
                btlCameraShot.lens -= speed << 7;
            }
            D_00165754 = btlCameraShot.lens;
            btlCameraShot.unk40 = func_00125A78();
            func_002590D8(D_001618A0, D_00161AA4 * func_00125A78(), D_00161AA8 - btlCameraShot.distance + btlCameraShot.distance * func_00125A78());
            D_0016189C = 1;
        }
    } else {
        if (D_00161808[1].held & 0x20000) {
            btlCameraShot.ry += speed << 7;
        } else if (D_00161808[1].held & 0x10000) {
            btlCameraShot.ry -= speed << 7;
        }
        if (D_00108040 & 0x10000) {
            if (D_00161808[1].held & 0x20) {
                btlCameraShot.distance += speed * 10.0f;
            } else if (D_00161808[1].held & 0x10) {
                btlCameraShot.distance -= speed * 10.0f;
            }
        }
    }
    if (!(D_00108040 & 0x10000)) {
        if (D_00161808[1].pressed & 0x10) {
            if (--D_00164B2C < 0) {
                D_00164B2C = 11;
            }
        } else if (D_00161808[1].pressed & 0x20) {
            if (++D_00164B2C >= 12) {
                D_00164B2C = 0;
            }
        } else if (D_00161808[1].pressed & 0xC0) {
            step = 1.0f;
            if (D_00161808[1].held & 4) {
                step = 10.0f;
            }
            if (D_00161808[1].pressed & 0x40) {
                step = -step;
            }
            switch (D_00164B2C) {
            case 0:
                if (step < 0.0f) {
                    if (--D_00164B38 < 0) {
                        D_00164B38 = 2;
                    }
                } else {
                    if (++D_00164B38 >= 3) {
                        D_00164B38 = 0;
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
                D_00165754 = btlCameraShot.lens;
                btlCameraShot.unk40 = func_00125A78();
                func_002590D8(D_001618A0, D_00161AA4 * func_00125A78(), D_00161AA8 - btlCameraShot.distance + btlCameraShot.distance * func_00125A78());
                D_0016189C = 1;
                break;
            }
        }
        PRINT(0x10007, STR_00167A60);
        if (D_00164B2C < 7) {
            func_0010E350(2, D_00164B2C + 9);
        } else {
            func_0010E350(0x16, D_00164B2C + 3);
        }
        if (D_00164B38 == 1) {
            PRINT(0x30009, STR_00167A70);
            COLOUR(0xFF808080);
        } else {
            COLOUR(0xFFC0C0C0);
        }
        PRINT(0x3000A, STR_00167A80, btlCameraShot.eyeX);
        PRINT(0x3000B, STR_00167A90, btlCameraShot.eyeY);
        ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000C, STR_00167AA0, btlCameraShot.eyeZ);
        if (D_00164B38 == 0) {
            PRINT(0x30009, STR_00167AB0);
            COLOUR(0xFF808080);
        } else {
            COLOUR(0xFFC0C0C0);
        }
        PRINT(0x3000D, STR_00167AC0, btlCameraShot.atX);
        PRINT(0x3000E, STR_00167A90, btlCameraShot.atY);
        PRINT(0x3000F, STR_00167AA0, btlCameraShot.atZ);
        if (D_00164B38 == 2) {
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
        if (D_0016D770 == func_00125DE0) {
            PRINT(0x30010, STR_00167B30);
            PRINT(0x30011, STR_00167B40, (*(f32 **)0x1020A4)[0], (*(f32 **)0x1020A4)[1], (*(f32 **)0x1020A4)[2]);
        }
    }
    switch (D_00164B38) {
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
