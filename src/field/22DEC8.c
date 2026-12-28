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
