#include "common.h"

typedef struct {
    u8 pad0[0xC];
    f32 scale;
} S249860;

extern s16 D_00249822;
extern S249860 *D_00249860;
extern S249860 *D_00249864;

void func_0022DEC8(void) {
    s32 step = (*(s32 (**)(s32))0x101900)(D_00249822 - 2);

    if (step >= 7) {
        D_00249860->scale = 0.5f;
        D_00249864->scale = 1.0f;
    } else {
        switch (step) {
        case 6:
            D_00249860->scale = 0.6f;
            D_00249864->scale = 1.0f;
            break;
        case 5:
            D_00249860->scale = 0.7f;
            D_00249864->scale = 1.0f;
            break;
        case 4:
            D_00249860->scale = 0.8f;
            D_00249864->scale = 1.0f;
            break;
        case 3:
            D_00249860->scale = 0.9f;
            D_00249864->scale = 1.0f;
            break;
        case 2:
            D_00249860->scale = 1.0f;
            D_00249864->scale = 0.9f;
            break;
        case 1:
            D_00249860->scale = 1.0f;
            D_00249864->scale = 0.7f;
            break;
        case 0:
            D_00249860->scale = 1.0f;
            D_00249864->scale = 0.5f;
            break;
        }
    }
}

extern s16 D_0023B380;
extern s16 D_0023B384;
extern s16 D_0023B386;
extern s16 D_0023B388;
extern s16 D_0023B38A;
extern s16 D_0023B38C;
extern f32 D_00249814;
extern s32 SndAlloc(s32);
extern s32 SndPlay(s32, s32);

void func_0022E060(void) {
    if (D_0023B384 > 0) {
        if (D_0023B386 == 0) {
            SndPlay(SndAlloc(0xDBF), 0xDBF);
            if (--D_0023B384 > 0) {
                D_0023B386 = 7;
            }
        } else {
            D_0023B386--;
        }
    }
    if (D_0023B380 == 0x13) {
        if (D_0023B388 == 0 && D_00249814 < -200.0f) {
            SndPlay(SndAlloc(0xDC1), 0xDC1);
            D_0023B388 = 1;
        }
        if (D_0023B38A == 0 && *(f32 *)D_00249860 < 1.0f) {
            SndPlay(SndAlloc(0xDC2), 0xDC2);
            D_0023B38A = 1;
        }
        if (240.0f < ((f32 *)D_00249860)[1]) {
            if (++D_0023B38C > 60) {
                SndPlay(SndAlloc(0xDC3), 0xDC3);
                D_0023B38C = -90;
            }
        } else if (D_0023B38C > 0) {
            D_0023B38C--;
        } else if (D_0023B38C < 0) {
            D_0023B38C++;
        }
    }
}
