#include "common.h"
#include "field_camera.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[0x24];
    void *object;
} Actor;

extern Actor *PartyMemberGet(s32);
extern void ObjGetPositionCam(void *, Vec *);

/* Sets up one axis of a scripted move of the eye. */
void CamScrPosInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera) {
    Vec other;

    if (cmd->from == CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            tween->start = camera->eye[0];
            break;
        case 1:
            tween->start = camera->eye[1];
            break;
        case 2:
            tween->start = camera->eye[2];
            break;
        }
    } else {
        tween->start = CamScrArgFloat(cmd->from);
    }
    if (cmd->to == CAM_SCR_PLAYER) {
        ObjGetPositionCam(PartyMemberGet(0)->object, &other);
        switch (axis) {
        case 0:
            tween->end = other.x;
            break;
        case 1:
            tween->end = other.y + 180.0;
            break;
        case 2:
            tween->end = other.z;
            break;
        }
    } else {
        tween->end = CamScrArgFloat(cmd->to);
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    tween->active = 1;
    tween->delta = tween->end - tween->start;
    tween->timer = 1;
    tween->count = 0;
    tween->cur = 0.0f;
}

/* The start of a scripted change of the field of view, in degrees. */
void CamScrPersInterpStart(CamScrInterp *out, CamScrInterpCmd *in, FieldCamera *camera) {
    if (in->from == CAM_SCR_KEEP) {
        out->start = camera->fov * 360.0 / 65536.0;
    } else {
        out->start = CamScrArgFloat(in->from);
    }
    out->end = CamScrArgFloat(in->to);
    out->total = in->total;
    out->period = in->period;
    out->mode = in->mode;
    out->active = 1;
    out->delta = out->end - out->start;
    out->timer = 1;
    out->count = 0;
    out->cur = 0.0f;
}
