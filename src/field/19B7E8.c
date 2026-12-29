#include "common.h"
#include "field_motion.h"

typedef struct {
    u8 pad0[0x40];
    f32 frame;
} Model;

extern s32 D_00237154; /* step of the gesture */
extern s32 D_00237158; /* frames into the step */
extern PartEvent D_00237050[];
extern PartEvent D_00237098[];

void ObjSetMotion(Model *model, s32 motion, f32 blend);
s32 func_00216D88(Model *model);
void FadeGet(f32 *a, f32 *b);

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
        FadeGet(&a, &b);
        if (b == 0.0f) {
            D_00237158 = 0;
            D_00237154++;
        }
        break;
    case 1:
        if (D_00237158 == 0) {
            ObjSetMotion(model, 2, 0.0f);
        }
        MotionPlayPartEvents(D_00237050, model->frame, model, other);
        if (!func_00216D88(model)) {
            D_00237158++;
            break;
        }
        D_00237158 = 0;
        D_00237154++;
    case 2:
        if (D_00237158 == 0) {
            ObjSetMotion(model, 3, 0.0f);
        }
        MotionPlayPartEvents(D_00237098, model->frame, model, other);
        if (!func_00216D88(model)) {
            D_00237158++;
        } else {
            D_00237158 = 0;
        }
        break;
    }
}
