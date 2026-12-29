#include "common.h"
#include "field_camera.h"

extern s32 gCamScrStartPitch;
extern s32 gCamScrStartYaw;
extern s32 gCamScrStartRoll;
extern s32 gCamScrMapPitch;
extern s32 gCamScrMapYaw;
extern s32 gCamScrMapRoll;

void CamScrTurnInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera) {
    f32 v;

    if (cmd->from == CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            tween->start = camera->pitch * 360.0 / 65536.0;
            break;
        case 1:
            tween->start = camera->yaw * 360.0 / 65536.0;
            v = tween->start;
            tween->start = CamAngleWrap180(v);
            break;
        case 2:
            tween->start = camera->roll * 360.0 / 65536.0;
            break;
        }
    } else {
        tween->start = CamScrArgFloat(cmd->from);
        if (axis == 1) {
            tween->start = CamAngleWrap180(tween->start);
        }
    }
    if (cmd->to == CAM_SCR_SAVESTART) {
        switch (axis) {
        case 0:
            tween->end = gCamScrStartPitch * 360.0 / 65536.0;
            break;
        case 1:
            tween->end = gCamScrStartYaw * 360.0 / 65536.0;
            break;
        case 2:
            tween->end = gCamScrStartRoll * 360.0 / 65536.0;
            break;
        }
    } else if (cmd->to == CAM_SCR_SAVEMAP) {
        switch (axis) {
        case 0:
            tween->end = gCamScrMapPitch * 360.0 / 65536.0;
            break;
        case 1:
            tween->end = gCamScrMapYaw * 360.0 / 65536.0;
            break;
        case 2:
            tween->end = gCamScrMapRoll * 360.0 / 65536.0;
            break;
        }
    } else {
        v = CamScrArgFloat(cmd->to);
        tween->end = v;
        if (axis == 1) {
            tween->end = CamAngleWrap180(v);
        }
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    switch (cmd->turnDir) {
    case 0:
        if (tween->start <= tween->end) {
            if (tween->end - tween->start > 180.0) {
                tween->end -= 360.0;
            }
        } else {
            if (tween->start - tween->end >= 180.0) {
                tween->end += 360.0;
            }
        }
        break;
    case 1:
        if (tween->start > tween->end) {
            tween->end += 360.0;
        }
        break;
    case 2:
        if (tween->start < tween->end) {
            tween->end -= 360.0;
        }
        break;
    }
    tween->cur = 0.0f;
    tween->delta = tween->end - tween->start;
    tween->active = 1;
    tween->count = 0;
    tween->timer = 1;
}
