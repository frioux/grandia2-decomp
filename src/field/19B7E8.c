#include "common.h"

typedef struct {
    u8 pad0[0x40];
    f32 frame;
} Model;

extern s32 D_00237154; /* step of the gesture */
extern s32 D_00237158; /* frames into the step */
extern u8 D_00237050[];
extern u8 D_00237098[];

void func_0019A608(Model *model, s32 motion, f32 blend);
void func_0019BB28(u8 *events, Model *model, s32 other, f32 frame);
s32 func_00216D88(Model *model);
void func_00222518(f32 *a, f32 *b);

void func_0019B7E8(s32 step, Model *model, s32 other) {
    f32 a;
    f32 b;

    if (step == 0) {
        D_00237154 = D_00237158 = 0;
    }
    switch (D_00237154) {
    case 0:
        if (D_00237158 == 0) {
            func_0019A608(model, 1, 0.0f);
        }
        D_00237158++;
        func_00222518(&a, &b);
        if (b == 0.0f) {
            D_00237158 = 0;
            D_00237154++;
        }
        break;
    case 1:
        if (D_00237158 == 0) {
            func_0019A608(model, 2, 0.0f);
        }
        func_0019BB28(D_00237050, model, other, model->frame);
        if (!func_00216D88(model)) {
            D_00237158++;
            break;
        }
        D_00237158 = 0;
        D_00237154++;
    case 2:
        if (D_00237158 == 0) {
            func_0019A608(model, 3, 0.0f);
        }
        func_0019BB28(D_00237098, model, other, model->frame);
        if (!func_00216D88(model)) {
            D_00237158++;
        } else {
            D_00237158 = 0;
        }
        break;
    }
}
