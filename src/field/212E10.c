#include "common.h"
#include "field_camera.h"

extern void *PartyLeaderGetPosition();
extern s32 D_00249368;

void func_00212E10(void) {
    FieldCamera *camera;
    f32 *angles;

    camera = CamGet();
    if (!(D_00249368 & 1)) {
        angles = PartyLeaderGetPosition();
        camera->lookAt[0] = angles[0];
        camera->lookAt[1] = angles[1] + 180.0f;
        camera->lookAt[2] = angles[2];
    }
}
