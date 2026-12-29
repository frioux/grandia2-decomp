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

/* Sets up one axis of a scripted move of the look-at point. */
void CamScrMoveInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera) {
    Vec other;

    if (cmd->from == CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            tween->start = camera->lookAt[0];
            break;
        case 1:
            tween->start = camera->lookAt[1];
            break;
        case 2:
            tween->start = camera->lookAt[2];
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
