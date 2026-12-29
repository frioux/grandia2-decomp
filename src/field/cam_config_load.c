/* Loading the map's camera settings. */
#include "common.h"
#include "field_map.h"

/* the map's record of its MapConfig */
typedef struct {
    s16 quietStream;
    u8 pad2[2];
    u16 soundControl;
    s16 footstepSound;
    f32 distanceScale;
    f32 depthScale;
    f32 yaw;
    s32 flags;
    f32 yawLimit[2];
    f32 view[7];        /* MapConfig's unk18 to camFov */
    s32 battle[3];
    u8 memberChr[5];
    u8 pad4D[3];
    u8 memberObj[5];
} CamConfigRecord;

extern MapTimeSetting *gFieldLightPresetData;
void PartyFootstepSetSound(s32);
void SndSetDistanceScale(f32);
void SndSetDepthScale(f32);

/* Takes the map's settings from its record of them. */
void FldCamConfigLoad(CamConfigRecord *s) {
    MapConfig *c = FldCamConfigGet();
    s32 i;

    c->quietStream = s->quietStream;
    c->flags = s->flags;
    c->soundControl = s->soundControl;
    c->yaw = s->yaw;
    PartyFootstepSetSound(s->footstepSound);
    SndSetDistanceScale(s->distanceScale);
    SndSetDepthScale(s->depthScale);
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
        c->member[i].chr = s->memberChr[i];
        c->member[i].obj = s->memberObj[i];
    }
}
