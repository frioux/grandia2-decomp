#include "common.h"
#include "field_motion.h"
#include "field_party.h"

extern s32 gPartyPickMotionDStep; /* step of the gesture */
extern s32 gPartyPickMotionDFrames; /* frames into the step */
extern PartEvent gPartyPickMotionDEvents2[];
extern PartEvent gPartyPickMotionDEvents3[];

void ObjSetMotion(FieldActorModel *model, s32 motion, f32 blend);
s32 ChrMotIsEnd(FieldActorModel *model);
void FadeGet(f32 *a, f32 *b);

/* As PartyPickMotionA, for the member five: motions 1, 2 and then 3 again and again. */
void PartyPickMotionD(s32 step, FieldActorModel *model, s32 other) {
    f32 a;
    f32 b;

    if (step == 0) {
        gPartyPickMotionDStep = gPartyPickMotionDFrames = 0;
    }
    switch (gPartyPickMotionDStep) {
    case 0:
        if (gPartyPickMotionDFrames == 0) {
            ObjSetMotion(model, 1, 0.0f);
        }
        gPartyPickMotionDFrames++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            gPartyPickMotionDFrames = 0;
            gPartyPickMotionDStep++;
        }
        break;
    case 1:
        if (gPartyPickMotionDFrames == 0) {
            ObjSetMotion(model, 2, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionDEvents2, model->frame, model, other);
        if (!ChrMotIsEnd(model)) {
            gPartyPickMotionDFrames++;
            break;
        }
        gPartyPickMotionDFrames = 0;
        gPartyPickMotionDStep++;
    case 2:
        if (gPartyPickMotionDFrames == 0) {
            ObjSetMotion(model, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionDEvents3, model->frame, model, other);
        if (!ChrMotIsEnd(model)) {
            gPartyPickMotionDFrames++;
        } else {
            gPartyPickMotionDFrames = 0;
        }
        break;
    }
}
