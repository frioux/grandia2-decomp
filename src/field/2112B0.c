#include "common.h"
#include "field_camera.h"

f32 CamScrArgFloat(s32 arg0) {
    return (*(f32 *)&arg0);
}

typedef struct {
    u8 pad0[0x24];
    void *model;
} S2112C0Obj;

extern S2112C0Obj *PartyMemberGet(s32);
extern void ObjGetPositionCam(void *, f32 *);

void CamScrSetMove(FieldCamera *camera, s32 axis, s32 value) {
    f32 v = CamScrArgFloat(value);
    f32 pos[4];

    if (value == CAM_SCR_KEEP) {
        return;
    }
    if (value == CAM_SCR_PLAYER) {
        ObjGetPositionCam(PartyMemberGet(0)->model, pos);
        switch (axis) {
        case 0:
            camera->lookAt[0] = pos[0];
            break;
        case 1:
            camera->lookAt[1] = pos[1] + 180.0f;
            break;
        case 2:
            camera->lookAt[2] = pos[2];
            break;
        }
    } else {
        switch (axis) {
        case 0:
            camera->lookAt[0] = v;
            break;
        case 1:
            camera->lookAt[1] = v;
            break;
        case 2:
            camera->lookAt[2] = v;
            break;
        }
    }
}
