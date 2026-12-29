#include "common.h"
#include "battle.h"
#include "slots.h"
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

extern View00126A10 D_00165738;
extern Shake00126A10 D_00165C88;
extern s32 btlFrameCount;
extern s32 D_00161890;
extern s32 btlMoviePlayer;
extern s32 D_00164B48;
extern volatile s32 btlFlags;
extern void BtlCamBlend(void);
extern void func_0010E170(f32 *);

#define RandF() ((f32) syRand() * 0.000030517578125f)
#define APPLY (*(void (**)(View00126A10 *)) njSetCameraSlot)

void func_00126A10(void) {
    f32 cos_pitch;
    f32 sin_pitch;
    f32 cos_yaw;
    f32 sin_yaw;
    f32 distance;
    f32 y;
    f32 t;
    f32 noise;

    BattleCamera *camera = &btlCamera;

    if (D_00161890 <= 0) {
        if ((btlFlags & 0xFFFF) != 0) {
            if (--camera->time <= 0) {
                camera->duration = 0;
            }
        } else if (D_00164B48 != 2) {
            camera->shot(camera, &btlCameraShot);
            BtlCamBlend();
        }
    }
    if (btlCameraShot.kind & 0x2000) {
        D_00165738.eye.x = btlCameraShot.offset.x;
        D_00165738.eye.y = btlCameraShot.offset.y;
        D_00165738.eye.z = btlCameraShot.offset.z;
        D_00165738.look.x = btlCameraShot.target.x - btlCameraShot.offset.x;
        D_00165738.look.y = btlCameraShot.target.y - btlCameraShot.offset.y;
        D_00165738.look.z = btlCameraShot.target.z - btlCameraShot.offset.z;
        btlCameraShot.distance = (*(f32 (**)(Vec3f *, Vec3f *)) njDistanceP2PSlot)(&btlCameraShot.target, &btlCameraShot.offset);
        btlCameraShot.pitch = acosf(-D_00165738.look.y / btlCameraShot.distance) * 65536.0 / 6.283184;
        btlCameraShot.distance /= btlCameraShot.unk40;
        btlCameraShot.yaw = ((f32 (*)(f32, f32)) *(s32 *) atan2fSlot)(D_00165738.look.x, D_00165738.look.z) * 65536.0 / 6.283184;
    } else {
        cos_pitch = njSin(btlCameraShot.pitch);
        sin_pitch = njCos(btlCameraShot.pitch);
        cos_yaw = njSin(btlCameraShot.yaw);
        sin_yaw = njCos(btlCameraShot.yaw);
        distance = btlCameraShot.distance * btlCameraShot.unk40;
        D_00165738.look.x = distance * cos_pitch * cos_yaw;
        D_00165738.look.y = -(distance * sin_pitch);
        D_00165738.look.z = distance * cos_pitch * sin_yaw;
        if (btlCameraShot.kind & 0x1000) {
            D_00165738.eye.x = btlCameraShot.offset.x;
            D_00165738.eye.y = btlCameraShot.offset.y;
            D_00165738.eye.z = btlCameraShot.offset.z;
            btlCameraShot.target.x = btlCameraShot.offset.x + D_00165738.look.x;
            btlCameraShot.target.y = btlCameraShot.offset.y + D_00165738.look.y;
            btlCameraShot.target.z = btlCameraShot.offset.z + D_00165738.look.z;
        } else {
            D_00165738.eye.x = btlCameraShot.offset.x = btlCameraShot.target.x - D_00165738.look.x;
            D_00165738.eye.y = btlCameraShot.offset.y = btlCameraShot.target.y - D_00165738.look.y;
            D_00165738.eye.z = btlCameraShot.offset.z = btlCameraShot.target.z - D_00165738.look.z;
            if (btlCameraShot.offset.y < 5.0f && (btlFlags & 0xFFFF) == 0) {
                D_00165738.eye.y = 5.0f;
                D_00165738.look.y = btlCameraShot.target.y - 5.0f;
            }
        }
    }
    D_00165738.roll = btlCameraShot.roll;
    if (D_00165C88.mode != 0) {
        if (D_00164B48 != 2) {
            if (D_00165C88.time > 0) {
                if (--D_00165C88.time <= 0 && D_00165C88.to == 0.0f && D_00165C88.to_noise == 0.0f) {
                    D_00165C88.offset = D_00165C88.previous = 0.0f;
                    D_00165C88.mode = 0;
                }
            }
        }
        if (btlFrameCount & 1) {
            D_00165C88.previous = D_00165C88.offset;
            if (D_00165C88.time <= 0) {
                D_00165C88.offset = D_00165C88.to + D_00165C88.to_noise * RandF();
            } else {
                t = (f32) D_00165C88.time / (f32) D_00165C88.duration;
                noise = RandF();
                D_00165C88.offset = (D_00165C88.from - D_00165C88.to) * t + D_00165C88.to + ((D_00165C88.from_noise - D_00165C88.to_noise) * t + D_00165C88.to_noise) * noise;
            }
            if (btlFrameCount & 2) {
                D_00165C88.offset = -D_00165C88.offset;
            }
        }
        if (D_00165C88.mode == 1) {
            y = D_00165738.eye.y;
            D_00165738.eye.y += D_00165C88.offset;
            APPLY(&D_00165738);
            D_00165738.eye.y = y;
        } else {
            f32 view[5];

            view[0] = 500.0f;
            view[1] = 640.0f;
            view[2] = 480.0f;
            view[3] = 320.0f;
            view[4] = D_00165C88.previous + 240.0f;
            func_0010E170(view);
            APPLY(&D_00165738);
            if (btlMoviePlayer != 0 && D_00165C88.unk28 < 0.0f) {
                (*(void (**)(s32, f32, f32)) movSetPositionSlot)(btlMoviePlayer, D_00165C88.unk24, D_00165C88.unk28 + D_00165C88.offset);
            }
        }
    } else {
        APPLY(&D_00165738);
    }
}
