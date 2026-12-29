#include "common.h"
#include "field_motion.h"
#include "field_party.h"

f32 fabsf(f32);

extern s32 gPartyPickMotionEStep; /* step of the gesture */
extern s32 gPartyPickMotionEFrames; /* frames into the step */
extern PartEvent gPartyPickMotionEEvents2[];
extern PartEvent gPartyPickMotionEEvents3[];

void ObjSetMotion(FieldActorModel *model, s32 motion, f32 blend);
s32 ChrMotIsEnd(FieldActorModel *model);
void FadeGet(f32 *a, f32 *b);

/* As PartyPickMotionA, for the member six: motions 1, 2 and then 3 again and again. */
void PartyPickMotionE(s32 step, FieldActorModel *model, s32 other) {
    f32 a;
    f32 b;

    if (step == 0) {
        gPartyPickMotionEStep = gPartyPickMotionEFrames = 0;
    }
    switch (gPartyPickMotionEStep) {
    case 0:
        if (gPartyPickMotionEFrames == 0) {
            ObjSetMotion(model, 1, 0.0f);
        }
        gPartyPickMotionEFrames++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            gPartyPickMotionEFrames = 0;
            gPartyPickMotionEStep++;
        }
        break;
    case 1:
        if (gPartyPickMotionEFrames == 0) {
            ObjSetMotion(model, 2, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionEEvents2, model->frame, model, other);
        if (!ChrMotIsEnd(model)) {
            gPartyPickMotionEFrames++;
            break;
        }
        gPartyPickMotionEFrames = 0;
        gPartyPickMotionEStep++;
    case 2:
        if (gPartyPickMotionEFrames == 0) {
            ObjSetMotion(model, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionEEvents3, model->frame, model, other);
        if (!ChrMotIsEnd(model)) {
            gPartyPickMotionEFrames++;
        } else {
            gPartyPickMotionEFrames = 0;
        }
        break;
    }
}

/* Plays the events of `frame` on the models `first` and `second`. */
void MotionPartEventsRun(PartEvent *event, f32 frame, void *first, void *second) {
    while (event->frame != 0xFFFF) {
        if (fabsf((s16)event->frame - frame) < 0.01f) {
            void *model = event->second == 0 ? first : second;

            if (!(event->flags & 0xFE)) {
                ChrModelSetPartVisible(model, event->part, ~event->flags & 1);
            }
        }
        if (frame + 1.0f < (s16)event->frame) {
            break;
        }
        event++;
    }
}
