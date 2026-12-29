#include "common.h"
#include "field_camera.h"

extern f32 gCamScrStartZoom;
extern f32 gCamScrMapZoom;

void CamScrZoomInterpStart(CamScrInterp *tween, CamScrInterpCmd *cmd, FieldCamera *camera) {
    if (cmd->from == CAM_SCR_KEEP) {
        tween->start = camera->zoom;
    } else {
        tween->start = CamScrArgFloat(cmd->from);
    }
    if (cmd->to == CAM_SCR_SAVESTART) {
        tween->end = gCamScrStartZoom;
    } else if (cmd->to == CAM_SCR_SAVEMAP) {
        tween->end = gCamScrMapZoom;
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
