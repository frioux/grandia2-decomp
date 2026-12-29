#include "common.h"
#include "field_camera.h"

extern void *PartyLeaderGetPosition();
extern s32 gCamLockFlags;

void CamFollowLeader(void) {
    FieldCamera *camera;
    f32 *angles;

    camera = CamGet();
    if (!(gCamLockFlags & 1)) {
        angles = PartyLeaderGetPosition();
        camera->lookAt[0] = angles[0];
        camera->lookAt[1] = angles[1] + 180.0f;
        camera->lookAt[2] = angles[2];
    }
}
