#include "common.h"
#include "field_motion.h"

typedef struct {
    u8 pad0[0x40];
    f32 frame;
} Model;

f32 fabsf(f32);

extern s32 D_0023715C; /* step of the gesture */
extern s32 D_00237160; /* frames into the step */
extern PartEvent D_002370C8[];
extern PartEvent D_002370F8[];

void ObjSetMotion(Model *model, s32 motion, f32 blend);
s32 func_00216D88(Model *model);
void FadeGet(f32 *a, f32 *b);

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
        FadeGet(&a, &b);
        if (b == 0.0f) {
            D_00237160 = 0;
            D_0023715C++;
        }
        break;
    case 1:
        if (D_00237160 == 0) {
            ObjSetMotion(model, 2, 0.0f);
        }
        MotionPlayPartEvents(D_002370C8, model->frame, model, other);
        if (!func_00216D88(model)) {
            D_00237160++;
            break;
        }
        D_00237160 = 0;
        D_0023715C++;
    case 2:
        if (D_00237160 == 0) {
            ObjSetMotion(model, 3, 0.0f);
        }
        MotionPlayPartEvents(D_002370F8, model->frame, model, other);
        if (!func_00216D88(model)) {
            D_00237160++;
        } else {
            D_00237160 = 0;
        }
        break;
    }
}

/* Plays the events of `frame` on the models `first` and `second`. */
void MotionPlayPartEvents(PartEvent *event, f32 frame, void *first, void *second) {
    while (event->frame != 0xFFFF) {
        if (fabsf((s16)event->frame - frame) < 0.01f) {
            void *model = event->second == 0 ? first : second;

            if (!(event->flags & 0xFE)) {
                ModelShowPart(model, event->part, ~event->flags & 1);
            }
        }
        if (frame + 1.0f < (s16)event->frame) {
            break;
        }
        event++;
    }
}
