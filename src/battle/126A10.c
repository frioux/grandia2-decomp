#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"
#pragma cc 991111-01

typedef struct {
    Vec3f eye;                  /* +0x0 */
    Vec3f look;                 /* +0xC */
    s32 roll;                   /* +0x18 */
} View00126A10;

typedef struct {
    s32 mode;                   /* +0x0 */
    s32 time;
    s32 duration;
    f32 from;                   /* +0xC */
    f32 to;
    f32 from_noise;             /* +0x14 */
    f32 to_noise;
    f32 offset;                 /* +0x1C */
    f32 previous;
    f32 unk24;
    f32 unk28;
} Shake00126A10;

extern View00126A10 btlCameraView;
extern Shake00126A10 btlCameraShake;
extern s32 btlFrameCount;
extern s32 btlSlowCounter;
extern s32 btlMoviePlayer;
extern s32 btlPauseState;
extern volatile s32 btlFlags;
extern void BtlCamBlend(void);
extern void BtlSetScreen(f32 *);

#define RandF() ((f32) syRand() * 0.000030517578125f)
#define APPLY (*(void (**)(View00126A10 *)) njSetCameraSlot)

void BtlCamUpdate(void) {
    f32 cos_pitch;
    f32 sin_pitch;
    f32 cos_yaw;
    f32 sin_yaw;
    f32 distance;
    f32 y;
    f32 t;
    f32 noise;

    BattleCamera *camera = &btlCamera;

    if (btlSlowCounter <= 0) {
        if ((btlFlags & 0xFFFF) != 0) {
            if (--camera->time <= 0) {
                camera->duration = 0;
            }
        } else if (btlPauseState != 2) {
            camera->shot(camera, &btlCameraShot);
            BtlCamBlend();
        }
    }
    if (btlCameraShot.kind & 0x2000) {
        btlCameraView.eye.x = btlCameraShot.offset.x;
        btlCameraView.eye.y = btlCameraShot.offset.y;
        btlCameraView.eye.z = btlCameraShot.offset.z;
        btlCameraView.look.x = btlCameraShot.target.x - btlCameraShot.offset.x;
        btlCameraView.look.y = btlCameraShot.target.y - btlCameraShot.offset.y;
        btlCameraView.look.z = btlCameraShot.target.z - btlCameraShot.offset.z;
        btlCameraShot.distance = (*(f32 (**)(Vec3f *, Vec3f *)) njDistanceP2PSlot)(&btlCameraShot.target, &btlCameraShot.offset);
        btlCameraShot.pitch = acosf(-btlCameraView.look.y / btlCameraShot.distance) * 65536.0 / 6.283184;
        btlCameraShot.distance /= btlCameraShot.unk40;
        btlCameraShot.yaw = ((f32 (*)(f32, f32)) *(s32 *) atan2fSlot)(btlCameraView.look.x, btlCameraView.look.z) * 65536.0 / 6.283184;
    } else {
        cos_pitch = njSin(btlCameraShot.pitch);
        sin_pitch = njCos(btlCameraShot.pitch);
        cos_yaw = njSin(btlCameraShot.yaw);
        sin_yaw = njCos(btlCameraShot.yaw);
        distance = btlCameraShot.distance * btlCameraShot.unk40;
        btlCameraView.look.x = distance * cos_pitch * cos_yaw;
        btlCameraView.look.y = -(distance * sin_pitch);
        btlCameraView.look.z = distance * cos_pitch * sin_yaw;
        if (btlCameraShot.kind & 0x1000) {
            btlCameraView.eye.x = btlCameraShot.offset.x;
            btlCameraView.eye.y = btlCameraShot.offset.y;
            btlCameraView.eye.z = btlCameraShot.offset.z;
            btlCameraShot.target.x = btlCameraShot.offset.x + btlCameraView.look.x;
            btlCameraShot.target.y = btlCameraShot.offset.y + btlCameraView.look.y;
            btlCameraShot.target.z = btlCameraShot.offset.z + btlCameraView.look.z;
        } else {
            btlCameraView.eye.x = btlCameraShot.offset.x = btlCameraShot.target.x - btlCameraView.look.x;
            btlCameraView.eye.y = btlCameraShot.offset.y = btlCameraShot.target.y - btlCameraView.look.y;
            btlCameraView.eye.z = btlCameraShot.offset.z = btlCameraShot.target.z - btlCameraView.look.z;
            if (btlCameraShot.offset.y < 5.0f && (btlFlags & 0xFFFF) == 0) {
                btlCameraView.eye.y = 5.0f;
                btlCameraView.look.y = btlCameraShot.target.y - 5.0f;
            }
        }
    }
    btlCameraView.roll = btlCameraShot.roll;
    if (btlCameraShake.mode != 0) {
        if (btlPauseState != 2) {
            if (btlCameraShake.time > 0) {
                if (--btlCameraShake.time <= 0 && btlCameraShake.to == 0.0f && btlCameraShake.to_noise == 0.0f) {
                    btlCameraShake.offset = btlCameraShake.previous = 0.0f;
                    btlCameraShake.mode = 0;
                }
            }
        }
        if (btlFrameCount & 1) {
            btlCameraShake.previous = btlCameraShake.offset;
            if (btlCameraShake.time <= 0) {
                btlCameraShake.offset = btlCameraShake.to + btlCameraShake.to_noise * RandF();
            } else {
                t = (f32) btlCameraShake.time / (f32) btlCameraShake.duration;
                noise = RandF();
                btlCameraShake.offset = (btlCameraShake.from - btlCameraShake.to) * t + btlCameraShake.to + ((btlCameraShake.from_noise - btlCameraShake.to_noise) * t + btlCameraShake.to_noise) * noise;
            }
            if (btlFrameCount & 2) {
                btlCameraShake.offset = -btlCameraShake.offset;
            }
        }
        if (btlCameraShake.mode == 1) {
            y = btlCameraView.eye.y;
            btlCameraView.eye.y += btlCameraShake.offset;
            APPLY(&btlCameraView);
            btlCameraView.eye.y = y;
        } else {
            f32 view[5];

            view[0] = 500.0f;
            view[1] = 640.0f;
            view[2] = 480.0f;
            view[3] = 320.0f;
            view[4] = btlCameraShake.previous + 240.0f;
            BtlSetScreen(view);
            APPLY(&btlCameraView);
            if (btlMoviePlayer != 0 && btlCameraShake.unk28 < 0.0f) {
                (*(void (**)(s32, f32, f32)) movSetPositionSlot)(btlMoviePlayer, btlCameraShake.unk24, btlCameraShake.unk28 + btlCameraShake.offset);
            }
        }
    } else {
        APPLY(&btlCameraView);
    }
}
