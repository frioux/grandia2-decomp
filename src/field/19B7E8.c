#include "common.h"

typedef struct {
    u8 pad0[0x40];
    f32 frame;
} Model;

extern s32 D_00237154; /* step of the gesture */
extern s32 D_00237158; /* frames into the step */
extern u8 D_00237050[];
extern u8 D_00237098[];

void ObjSetMotion(Model *model, s32 motion, f32 blend);
void MotionPartEventsRun(u8 *events, Model *model, s32 other, f32 frame);
s32 ChrMotIsEnd(Model *model);
void func_00222518(f32 *a, f32 *b);

void PartyPickMotionD(s32 step, Model *model, s32 other) {
    f32 a;
    f32 b;

    if (step == 0) {
        D_00237154 = D_00237158 = 0;
    }
    switch (D_00237154) {
    case 0:
        if (D_00237158 == 0) {
            ObjSetMotion(model, 1, 0.0f);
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
            ObjSetMotion(model, 2, 0.0f);
        }
        MotionPartEventsRun(D_00237050, model, other, model->frame);
        if (!ChrMotIsEnd(model)) {
            D_00237158++;
            break;
        }
        D_00237158 = 0;
        D_00237154++;
    case 2:
        if (D_00237158 == 0) {
            ObjSetMotion(model, 3, 0.0f);
        }
        MotionPartEventsRun(D_00237098, model, other, model->frame);
        if (!ChrMotIsEnd(model)) {
            D_00237158++;
        } else {
            D_00237158 = 0;
        }
        break;
    }
}
