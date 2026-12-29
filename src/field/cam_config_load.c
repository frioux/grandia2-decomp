/* Loading the map's camera settings. */
#include "common.h"
#include "field_map.h"

typedef struct {
    s16 quietStream;
    u8 unk2[0x2];
    u16 soundControl;
    s16 footsteps;
    f32 soundDistance;
    f32 soundDepth;
    f32 yaw;
    s32 flags;
    f32 yawLimit[2];
    f32 view[7]; /* unk18, then the pitch, yaw, zoom and field of view */
    s32 battle[3];
    u8 chr[5];
    u8 unk4D[0x3];
    u8 obj[5];
} Src;

extern MapTimeSetting *gFieldLightPresetData;
void PartyFootstepSetSound(s32);
void SndSetDistanceScale(f32);
void SndSetDepthScale(f32);

/* Sets up the camera from a map's description of it. */
void FldCamConfigLoad(Src *s) {
    MapConfig *c = FldCamConfigGet();
    s32 i;

    c->quietStream = s->quietStream;
    c->flags = s->flags;
    c->soundControl = s->soundControl;
    c->yaw = s->yaw;
    PartyFootstepSetSound(s->footsteps);
    SndSetDistanceScale(s->soundDistance);
    SndSetDepthScale(s->soundDepth);
    for (i = 0; i < 2; i++) {
        c->yawLimit[i] = s->yawLimit[i];
        while (c->yawLimit[i] < -180.0f) {
            c->yawLimit[i] = (double)c->yawLimit[i] + 360.0;
        }
        while (180.0f < c->yawLimit[i]) {
            c->yawLimit[i] = (double)c->yawLimit[i] - 360.0;
        }
    }
    c->unk18[0] = s->view[0];
    c->times = gFieldLightPresetData;
    c->unk18[1] = s->view[1];
    c->unk18[2] = s->view[2];
    c->camPitch = s->view[3];
    c->camYaw = s->view[4];
    c->camZoom = s->view[5];
    c->camFov = s->view[6];
    for (i = 0; i < 3; i++) {
        c->battle[i] = s->battle[i];
    }
    for (i = 0; i < 5; i++) {
        c->member[i].chr = s->chr[i];
        c->member[i].obj = s->obj[i];
    }
}
