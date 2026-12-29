#include "common.h"

typedef struct {
    u8 pad0[0x40];
    f32 frame;
} Model;

extern s32 D_0023715C; /* step of the gesture */
extern s32 D_00237160; /* frames into the step */
extern u8 D_002370C8[];
extern u8 D_002370F8[];

void ObjSetMotion(Model *model, s32 motion, f32 blend);
void MotionPartEventsRun(u8 *events, Model *model, s32 other, f32 frame);
s32 ChrMotIsEnd(Model *model);
void func_00222518(f32 *a, f32 *b);

void PartyPickMotionE(s32 step, Model *model, s32 other) {
    f32 a;
    f32 b;

    if (step == 0) {
        D_0023715C = D_00237160 = 0;
    }
    switch (D_0023715C) {
    case 0:
        if (D_00237160 == 0) {
            ObjSetMotion(model, 1, 0.0f);
        }
        D_00237160++;
        func_00222518(&a, &b);
        if (b == 0.0f) {
            D_00237160 = 0;
            D_0023715C++;
        }
        break;
    case 1:
        if (D_00237160 == 0) {
            ObjSetMotion(model, 2, 0.0f);
        }
        MotionPartEventsRun(D_002370C8, model, other, model->frame);
        if (!ChrMotIsEnd(model)) {
            D_00237160++;
            break;
        }
        D_00237160 = 0;
        D_0023715C++;
    case 2:
        if (D_00237160 == 0) {
            ObjSetMotion(model, 3, 0.0f);
        }
        MotionPartEventsRun(D_002370F8, model, other, model->frame);
        if (!ChrMotIsEnd(model)) {
            D_00237160++;
        } else {
            D_00237160 = 0;
        }
        break;
    }
}
