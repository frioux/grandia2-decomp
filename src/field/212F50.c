#include "common.h"
#include "field_camera.h"

extern s32 CamTiltModeGet();
extern void CamTiltModeSet();

void func_00212F50(CamPad *pad, FieldCamera *camera) {
    if (CamTiltModeGet() != 1) {
        if (!(pad->unkC & 2)) {
            CamTiltModeSet();
        }
    }
}
