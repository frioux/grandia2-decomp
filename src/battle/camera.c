/* The battle's camera: the shots, the move from one view to the next, the shake, and the view made of them each frame. */
#pragma cc 991111-01
#include "common.h"
#include "slots.h"
#include "btl_camera.h"
#include "btl_unit.h"
#include "btl_tables.h"

/* where the main program leaves the camera of a motion */
#define POSE (*(CameraView **)0x1020A4)

/* matching quirk: the calls of BtlCamProcMotion read their slots as numbers,
 * which keeps the reads in order with the camera's integers */
#define ACOS ((f32 (*)(f32))*(s32 *)acosfSlot)
#define ATAN2 ((f32 (*)(f32, f32))*(s32 *)atan2fSlot)
#define SIN ((f32 (*)(s32))*(s32 *)njSinSlot)
#define COS ((f32 (*)(s32))*(s32 *)njCosSlot)
#define LENGTH ((f32 (*)(NJS_VECTOR *, NJS_VECTOR *))*(s32 *)njDistanceP2PSlot)

#define ANGLE(x) ((s32)((x) * 65536.0 / 6.283184))

extern f32 fabsf(f32);
extern u8 btlOptionFlags;
extern u32 btlPadPressed;
extern s32 btlFrameCount;
extern s32 btlSlowCounter;
extern s32 btlMoviePlayer;
extern s32 btlPauseState;
extern void BtlSetScreen(f32 *);
extern f32 BtlUnitTop(u32);
/* the camera that follows a unit: its speeds, and how far it looks ahead */
extern f32 btlCamChaseVelX;
extern f32 btlCamChaseVelZ;
extern f32 btlCamChaseOfsX;

void BtlCamProcOverview(BattleCamera *camera, CameraShot *shot);
void BtlCamProcFixed(BattleCamera *camera, CameraShot *shot);
void BtlCamProcChaseUnit(BattleCamera *camera, CameraShot *shot);
void BtlCamProcBehindUnit(BattleCamera *camera, CameraShot *shot);
void BtlCamProcActorAndTarget(BattleCamera *camera, CameraShot *shot);
void BtlCamProcSideOn(BattleCamera *camera, CameraShot *shot);
void BtlCamProcUnitPair(BattleCamera *camera, CameraShot *shot);
void BtlCamProcTargets(BattleCamera *camera, CameraShot *shot);

void BtlCamInit(void) {
    njInitCamera(&btlCameraView);
    btlCameraView.ang = 0x2000;
    btlCameraShot.kind = 0;
    btlCameraShot.fov = 0x2000;
    btlCameraShot.fovScale = BtlCamFovScale();
    CameraStart(SHOT_VIEW, 0, NULL, NULL);
    btlCameraShot.view = 0;
    btlCameraShot.viewUnit = 0;
    btlCameraShake.mode = 0;
    btlCameraShake.offset = btlCameraShake.previous = 0.0f;
}

/* The view's horizontal half-angle as a ratio to the 4:3 screen's. */
f32 BtlCamFovScale(void) {
    f32 c = njSin((s32)(btlCameraShot.fov * 0.5f));
    f32 s = njCos((s32)(btlCameraShot.fov * 0.5f));

    return s / c * 0.57735026f;
}

/* Starts camera shot `kind`, moving there from the current view over `time`
 * frames; SHOT_CUSTOM is for a function of the caller's. */
void CameraStart(s32 kind, s32 time, Actor *actor, CameraProc proc) {
    BattleCamera *camera = &btlCamera;
    s32 pitch, yaw, roll;
    f32 distance;

    btlCameraShot.kind = kind;
    btlCameraShot.step = 0;
    camera->time = time;
    btlCameraShot.actor = actor;
    camera->duration = time;
    camera->fromTarget = btlCameraShot.target;
    camera->target = camera->fromTarget;
    pitch = (u16)btlCameraShot.pitch;
    yaw = (u16)btlCameraShot.yaw;
    roll = (u16)btlCameraShot.roll;
    distance = btlCameraShot.distance;
    camera->fromEye = btlCameraShot.eye;
    camera->eye = camera->fromEye;
    camera->fromPitch = pitch;
    camera->fromYaw = yaw;
    camera->fromRoll = roll;
    camera->fromDistance = distance;
    camera->pitch = pitch;
    camera->yaw = yaw;
    camera->roll = roll;
    camera->distance = distance;
    switch (kind) {
    case SHOT_CUSTOM:
        camera->proc = proc;
        break;
    case SHOT_VIEW:
        switch (btlCameraShot.view) {
        case 1:
            camera->proc = BtlCamProcFixed;
            break;
        case 2:
            camera->proc = BtlCamProcChaseUnit;
            break;
        case 3:
            camera->proc = BtlCamProcBehindUnit;
            break;
        default:
            camera->proc = BtlCamProcOverview;
            break;
        }
        break;
    case SHOT_WATCH:
        camera->proc = BtlCamProcWatchActor;
        break;
    case SHOT_ACTOR_TARGET:
        camera->proc = BtlCamProcActorAndTarget;
        break;
    case SHOT_SIDE:
        camera->proc = BtlCamProcSideOn;
        break;
    case SHOT_PAIR:
        camera->proc = BtlCamProcUnitPair;
        break;
    case SHOT_FIXED:
        camera->proc = BtlCamProcFixed;
        break;
    case SHOT_OVERVIEW:
        camera->proc = BtlCamProcOverviewInit;
        break;
    case SHOT_TARGETS:
        camera->proc = BtlCamProcTargets;
        break;
    }
}

void BtlCamMotionStart(void *model, CameraMotion *motion, s32 time) {
    BattleCamera *camera = &btlCamera;

    camera->time = time;
    btlCameraShot.kind = 0;
    camera->duration = time;
    camera->fromTarget = btlCameraShot.target;
    camera->target = camera->fromTarget;
    camera->fromEye = btlCameraShot.eye;
    camera->eye = camera->fromEye;
    camera->pitch = camera->fromPitch = (u16)btlCameraShot.pitch;
    camera->yaw = camera->fromYaw = (u16)btlCameraShot.yaw;
    camera->roll = camera->fromRoll = (u16)btlCameraShot.roll;
    camera->distance = camera->fromDistance = btlCameraShot.distance;
    camera->proc = BtlCamProcMotion;
    btlCamMotion.model = model;
    btlCamMotion.motion = motion;
    btlCamMotion.speed = 0.5f;
    btlCamMotion.frame = 0.0f;
    btlCamMotion.offset.x = 0.0f;
    btlCamMotion.offset.y = 0.0f;
    btlCamMotion.offset.z = 0.0f;
    btlCamMotion.zoom = 0.0f;
    btlCamMotion.distance = 0.0f;
    btlCamMotion.pitch = 0;
    btlCamMotion.yaw = 0;
    btlCamMotion.roll = 0;
    btlCamMotion.mode = 0;
}

/* Moves the battle's camera along its motion: the pose of the current frame, turned and shifted by btlCamMotion. */
void BtlCamProcMotion(BattleCamera *camera, CameraShot *shot) {
    NJS_VECTOR zero;
    NJS_VECTOR pos;
    NJS_VECTOR at;
    f32 reach;
    f32 c;
    s32 around;

    if (btlCamMotion.frame >= (f32)(u32) (btlCamMotion.motion->frames - 1)) {
        btlCamMotion.frame = (u32) (btlCamMotion.motion->frames - 1);
    }
    ((void (*)(s32, CameraMotion *, f32))*(s32 *)njCameraMotion_2Slot)(btlCamMotion.model, btlCamMotion.motion, btlCamMotion.frame);
    if (btlCamMotion.mode == CAM_MOTION_EYE) {
        btlCameraShot.kind = SHOT_FROM_EYE;
        camera->eye.y = POSE->p.y;
        camera->eye.y += btlCamMotion.zoom * -POSE->v.y + btlCamMotion.offset.y;
        camera->pitch = ANGLE(ACOS(-POSE->v.y));
        camera->roll = (POSE->roll + btlCamMotion.roll) & 0xFFFF;
        reach = SQRT(POSE->p.x * POSE->p.x + POSE->p.z * POSE->p.z);
        around = ANGLE(ATAN2(POSE->p.x, POSE->p.z)) + btlCamMotion.yaw + 0x8000;
        reach += btlCamMotion.zoom * SQRT(1.0f - POSE->v.y * POSE->v.y);
        camera->eye.x = SIN(around) * reach + btlCamMotion.offset.x;
        camera->eye.z = COS(around) * reach + btlCamMotion.offset.z;
        camera->yaw = (ANGLE(ATAN2(POSE->v.x, POSE->v.z)) + btlCamMotion.yaw + 0x8000) & 0xFFFF;
        c = fabsf(SIN(camera->pitch));
        if (c < 0.01f) {
            camera->distance = camera->eye.y / btlCameraShot.fovScale;
        } else {
            camera->distance = reach / c / btlCameraShot.fovScale;
        }
    } else if (btlCamMotion.mode == CAM_MOTION_TARGET) {
        btlCameraShot.kind = 0;
        camera->pitch = (ANGLE(ACOS(-POSE->v.y)) + btlCamMotion.pitch) & 0xFFFF;
        camera->yaw = (ANGLE(ATAN2(-POSE->v.x, -POSE->v.z)) + btlCamMotion.yaw) & 0xFFFF;
        camera->roll = (POSE->roll + btlCamMotion.roll) & 0xFFFF;
        if (btlCamMotion.distance > 0.0f) {
            reach = btlCamMotion.distance;
        } else {
            zero.x = zero.y = zero.z = 0.0f;
            pos.x = POSE->p.x;
            pos.y = POSE->p.y;
            pos.z = POSE->p.z;
            reach = LENGTH(&zero, &pos);
        }
        {
            at.x = POSE->p.x + reach * POSE->v.x;
            at.y = POSE->p.y + reach * POSE->v.y;
            at.z = POSE->p.z + reach * POSE->v.z;
            ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
            njUnitMatrix(0);
            ((void (*)(s32, s32))*(s32 *)njRotateYSlot)(0, camera->yaw);
            ((void (*)(s32, NJS_VECTOR *, NJS_VECTOR *))*(s32 *)njCalcPointSlot)(0, &at, &camera->target);
            ((s32 (*)(void))*(s32 *)njPopMatrixExSlot)();
        }
        camera->target.x += btlCamMotion.offset.x;
        camera->target.y += btlCamMotion.offset.y;
        camera->target.z += btlCamMotion.offset.z;
        camera->distance = reach / btlCameraShot.fovScale + btlCamMotion.zoom;
    } else {
        btlCameraShot.kind = SHOT_FROM_EYE;
        camera->eye.x = POSE->p.x + btlCamMotion.offset.x;
        camera->eye.y = POSE->p.y + btlCamMotion.offset.y;
        camera->eye.z = POSE->p.z + btlCamMotion.offset.z;
        camera->pitch = (ANGLE(ACOS(POSE->v.y)) + btlCamMotion.pitch) & 0xFFFF;
        camera->yaw = (ANGLE(ATAN2(POSE->v.x, POSE->v.z)) + btlCamMotion.yaw) & 0xFFFF;
        camera->roll = (POSE->roll + btlCamMotion.roll) & 0xFFFF;
        if (btlCamMotion.distance > 0.0f) {
            camera->distance = btlCamMotion.distance;
        } else {
            zero.x = zero.y = zero.z = 0.0f;
            pos.x = POSE->p.x;
            pos.y = POSE->p.y;
            pos.z = POSE->p.z;
            camera->distance = LENGTH(&zero, &pos);
        }
    }
    btlCamMotion.frame += btlCamMotion.speed;
}

/* pad buttons pressed */
/* Changes the camera's view while the party chooses commands: one button goes
 * round the four views, two others round the party. */
void BtlCamViewInput(void) {
    if (!(btlOptionFlags & 0x10)) {
        btlCameraShot.view = 0;
        if ((btlCameraShot.kind & SHOT_KIND) == SHOT_VIEW) {
            CameraStart(SHOT_VIEW, 0x40, NULL, NULL);
        }
    } else {
        if (btlPadPressed & 0x400) {
            btlCameraShot.view++;
            if (btlCameraShot.view >= 4) {
                btlCameraShot.view = 0;
            }
            if ((btlCameraShot.kind & SHOT_KIND) == SHOT_VIEW) {
                CameraStart(SHOT_VIEW, 0x40, NULL, NULL);
                NO_TAIL_CALL();
            }
        } else if (btlCameraShot.view >= 2) {
            if (btlPadPressed & 0x30000) {
                if (btlPadPressed & 0x20000) {
                    do {
                        if (btlCameraShot.viewUnit > 0) {
                            btlCameraShot.viewUnit = btlCameraShot.viewUnit - 1;
                        } else {
                            btlCameraShot.viewUnit = 3;
                        }
                    } while (btlUnits[btlCameraShot.viewUnit].life == UNIT_NONE);
                } else {
                    do {
                        if (btlCameraShot.viewUnit < 3) {
                            btlCameraShot.viewUnit++;
                        } else {
                            btlCameraShot.viewUnit = 0;
                        }
                    } while (btlUnits[btlCameraShot.viewUnit].life == UNIT_NONE);
                }
            }
        }
    }
}

/* Moves the view a step along the camera move in progress. */
void BtlCamBlend(void) {
    f32 t;
    f32 eased;
    s32 yaw;
    s32 roll;
    BattleCamera *camera = &btlCamera;

    if (camera->duration == 0) {
        btlCameraShot.target = camera->target;
        btlCameraShot.eye = camera->eye;
        *(NJS_VECTOR *)&btlCameraShot.pitch = *(NJS_VECTOR *)&camera->pitch;
        btlCameraShot.distance = camera->distance;
        return;
    }
    t = 1.0f - (*(f32 (**)(f32, f32))powfSlot)((f32)camera->time / (f32)camera->duration, 3.0f);
    eased = (njCos((s32)((f32)camera->time / (f32)camera->duration * 32768.0f)) + 1.0f) * 0.5f;
    btlCameraShot.distance = camera->fromDistance + (camera->distance - camera->fromDistance) * t;
    btlCameraShot.target.x = camera->fromTarget.x + (camera->target.x - camera->fromTarget.x) * t;
    btlCameraShot.target.y = camera->fromTarget.y + (camera->target.y - camera->fromTarget.y) * t;
    btlCameraShot.target.z = camera->fromTarget.z + (camera->target.z - camera->fromTarget.z) * t;
    btlCameraShot.eye.x = camera->fromEye.x + (camera->eye.x - camera->fromEye.x) * t;
    btlCameraShot.eye.y = camera->fromEye.y + (camera->eye.y - camera->fromEye.y) * t;
    btlCameraShot.eye.z = camera->fromEye.z + (camera->eye.z - camera->fromEye.z) * t;
    btlCameraShot.pitch = (s32)((f32)camera->fromPitch + (f32)(camera->pitch - camera->fromPitch) * eased);
    yaw = (camera->yaw - camera->fromYaw) & 0xFFFF;
    if (yaw < 0x8000) {
        btlCameraShot.yaw = (s32)((f32)camera->fromYaw + (f32)yaw * eased);
    } else {
        btlCameraShot.yaw = (s32)((f32)camera->fromYaw - (f32)(0x10000 - yaw) * eased);
    }
    roll = (camera->roll - camera->fromRoll) & 0xFFFF;
    if (roll < 0x8000) {
        btlCameraShot.roll = (s32)((f32)camera->fromRoll + (f32)roll * t);
    } else {
        btlCameraShot.roll = (s32)((f32)camera->fromRoll - (f32)(0x10000 - roll) * t);
    }
    if (--camera->time <= 0) {
        camera->duration = 0;
    }
}

/* Shakes the view, or the screen, from one strength to another over some
 * frames, for ever when the last is not 0. */
void BtlCamShakeStart(s32 time, f32 from, f32 to, f32 fromNoise, f32 toNoise, s32 screen) {
    if (time == 0 && to == 0.0f && toNoise == 0.0f) {
        btlCameraShake.mode = 0;
        btlCameraShake.offset = btlCameraShake.previous = 0.0f;
        return;
    }
    if (screen == 0) {
        btlCameraShake.mode = 1;
    } else {
        btlCameraShake.mode = 2;
    }
    btlCameraShake.duration = time;
    btlCameraShake.time = time;
    btlCameraShake.from = from;
    btlCameraShake.to = to;
    btlCameraShake.fromNoise = fromNoise;
    btlCameraShake.toNoise = toNoise;
    btlCameraShake.movieX = btlCameraShake.movieY = 0.0f;
}

/* The movie to shake with the screen, and where it is. */
void BtlCamShakeSetMoviePos(f32 x, f32 y) {
    btlCameraShake.movieX = x;
    btlCameraShake.movieY = y;
}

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
            camera->proc(camera, &btlCameraShot);
            BtlCamBlend();
        }
    }
    if (btlCameraShot.kind & SHOT_POINTS) {
        btlCameraView.p.x = btlCameraShot.eye.x;
        btlCameraView.p.y = btlCameraShot.eye.y;
        btlCameraView.p.z = btlCameraShot.eye.z;
        btlCameraView.v.x = btlCameraShot.target.x - btlCameraShot.eye.x;
        btlCameraView.v.y = btlCameraShot.target.y - btlCameraShot.eye.y;
        btlCameraView.v.z = btlCameraShot.target.z - btlCameraShot.eye.z;
        btlCameraShot.distance = njDistanceP2P(&btlCameraShot.target, &btlCameraShot.eye);
        btlCameraShot.pitch = acosf(-btlCameraView.v.y / btlCameraShot.distance) * 65536.0 / 6.283184;
        btlCameraShot.distance /= btlCameraShot.fovScale;
        btlCameraShot.yaw = ATAN2(btlCameraView.v.x, btlCameraView.v.z) * 65536.0 / 6.283184;
    } else {
        cos_pitch = njSin(btlCameraShot.pitch);
        sin_pitch = njCos(btlCameraShot.pitch);
        cos_yaw = njSin(btlCameraShot.yaw);
        sin_yaw = njCos(btlCameraShot.yaw);
        distance = btlCameraShot.distance * btlCameraShot.fovScale;
        btlCameraView.v.x = distance * cos_pitch * cos_yaw;
        btlCameraView.v.y = -(distance * sin_pitch);
        btlCameraView.v.z = distance * cos_pitch * sin_yaw;
        if (btlCameraShot.kind & SHOT_FROM_EYE) {
            btlCameraView.p.x = btlCameraShot.eye.x;
            btlCameraView.p.y = btlCameraShot.eye.y;
            btlCameraView.p.z = btlCameraShot.eye.z;
            btlCameraShot.target.x = btlCameraShot.eye.x + btlCameraView.v.x;
            btlCameraShot.target.y = btlCameraShot.eye.y + btlCameraView.v.y;
            btlCameraShot.target.z = btlCameraShot.eye.z + btlCameraView.v.z;
        } else {
            btlCameraView.p.x = btlCameraShot.eye.x = btlCameraShot.target.x - btlCameraView.v.x;
            btlCameraView.p.y = btlCameraShot.eye.y = btlCameraShot.target.y - btlCameraView.v.y;
            btlCameraView.p.z = btlCameraShot.eye.z = btlCameraShot.target.z - btlCameraView.v.z;
            if (btlCameraShot.eye.y < 5.0f && (btlFlags & 0xFFFF) == 0) {
                btlCameraView.p.y = 5.0f;
                btlCameraView.v.y = btlCameraShot.target.y - 5.0f;
            }
        }
    }
    btlCameraView.roll = btlCameraShot.roll;
    if (btlCameraShake.mode != 0) {
        if (btlPauseState != 2) {
            if (btlCameraShake.time > 0) {
                if (--btlCameraShake.time <= 0 && btlCameraShake.to == 0.0f && btlCameraShake.toNoise == 0.0f) {
                    btlCameraShake.offset = btlCameraShake.previous = 0.0f;
                    btlCameraShake.mode = 0;
                }
            }
        }
        if (btlFrameCount & 1) {
            btlCameraShake.previous = btlCameraShake.offset;
            if (btlCameraShake.time <= 0) {
                btlCameraShake.offset = btlCameraShake.to + btlCameraShake.toNoise * RANDOM();
            } else {
                t = (f32)btlCameraShake.time / (f32)btlCameraShake.duration;
                noise = RANDOM();
                btlCameraShake.offset = (btlCameraShake.from - btlCameraShake.to) * t + btlCameraShake.to + ((btlCameraShake.fromNoise - btlCameraShake.toNoise) * t + btlCameraShake.toNoise) * noise;
            }
            if (btlFrameCount & 2) {
                btlCameraShake.offset = -btlCameraShake.offset;
            }
        }
        if (btlCameraShake.mode == 1) {
            y = btlCameraView.p.y;
            btlCameraView.p.y += btlCameraShake.offset;
            njSetCamera(&btlCameraView);
            btlCameraView.p.y = y;
        } else {
            f32 view[5];

            view[0] = 500.0f;
            view[1] = 640.0f;
            view[2] = 480.0f;
            view[3] = 320.0f;
            view[4] = btlCameraShake.previous + 240.0f;
            BtlSetScreen(view);
            njSetCamera(&btlCameraView);
            if (btlMoviePlayer != 0 && btlCameraShake.movieY < 0.0f) {
                movSetPosition(btlMoviePlayer, btlCameraShake.movieX, btlCameraShake.movieY + btlCameraShake.offset);
            }
        }
    } else {
        njSetCamera(&btlCameraView);
    }
}

void BtlCamCalcUnitsCentre(f32 *x, f32 *z, s32 weighted) {
    f32 total;
    f32 sum_x;
    f32 sum_z;
    Actor *unit = btlUnits;
    s32 i;

    sum_x = sum_z = total = 0.0f;
    if (weighted == 0) {
        for (i = 0xB; i >= 0; i--, unit++) {
            if ((unit->life >= UNIT_IN_FIGHT) && (unit->owner == 0)) {
                total += 1.0f;
                sum_x += unit->position.x;
                sum_z += unit->position.z;
            }
        }
    } else {
        for (i = 0; i < 0xC; i++, unit++) {
            if ((unit->life >= UNIT_IN_FIGHT) && (unit->owner == 0)) {
                f32 pz;
                f32 px;
                f32 w;
                f32 u;
                f32 t;
                f32 v;
                w = unit->charge;
                if (w > 1.0f) {
                    w = 1.0f;
                }
                if (btlHitStoredDamage[unit->index] > 0) {
                    px = unit->position.x;
                    pz = unit->position.z;
                    total += 1.0f;
                    sum_x += px;
                    sum_z += pz;
                } else if (unit->turnPhase == TURN_PREPARING) {
                    if (w == 0.0f) {
                        px = unit->position.x;
                        pz = unit->position.z;
                        total += 96.0f;
                        sum_x += px * 96.0f;
                        sum_z += pz * 96.0f;
                        if (btlUnits[unit->target].life > 0) {
                            total += 144.0f;
                            sum_x += btlUnits[unit->target].position.x * 144.0f;
                            sum_z += btlUnits[unit->target].position.z * 144.0f;
                        }
                    } else {
                        px = unit->position.x;
                        pz = unit->position.z;
                        t = (1.0f - w) * 8.0f + 16.0f;
                        total += t;
                        sum_z += pz * t;
                        sum_x += px * t;
                    }
                } else {
                    v = (1.0f - w) * 4.0f + 1.0f;
                    px = unit->position.x;
                    pz = unit->position.z;
                    total += v;
                    sum_z += pz * v;
                    sum_x += px * v;
                }
                if (i < 4) {
                    u = (f32)(5 - btlPartyLeft) * 2.0f;
                    total += u;
                    sum_z += pz * u;
                    sum_x += px * u;
                }
            }
        }
    }
    total = 1.0f / total;
    *x = sum_x * total;
    *z = sum_z * total;
}

/* The distance from (x, z) to the farthest unit on the field, and which. */
f32 BtlCamFarthestUnitDist(s32 *index, f32 x, f32 z) {
    f32 best = 0.0f;
    s32 i;
    s32 found;
    Actor *e = btlUnits;

    for (i = 0; i < 0xC; i++, e++) {
        if (e->life >= UNIT_IN_FIGHT) {
            f32 dx = e->position.x - x;
            f32 dz = e->position.z - z;
            f32 d = njSqrt(dx * dx + dz * dz);

            if (best < d) {
                best = d;
                found = i;
            }
        }
    }
    if (index != NULL) {
        *index = found;
    }
    return best;
}

/* The first of the views a player can choose: follows the middle of the
 * fight, weighted to who is acting, a quarter of the way at a time. */
void BtlCamProcOverview(BattleCamera *camera, CameraShot *shot) {
    f32 x;
    f32 z;
    f32 far;
    s32 angle;

    if (shot->step == 0) {
        camera->yawStep = 0;
        camera->pitchStep = 0;
        camera->targetStep.x = camera->targetStep.z = camera->distanceStep = 0.0f;
        shot->step++;
        shot->timer = 0;
    }
    BtlCamCalcUnitsCentre(&x, &z, 0);
    far = BtlCamFarthestUnitDist(NULL, x, z);
    camera->distanceStep = (camera->distanceStep + (far + 192.0f - shot->distance - camera->distanceStep) * 0.05f) * 0.25f;
    BtlCamCalcUnitsCentre(&x, &z, 1);
    if (gSpecialBattle != 4 && (u32)(gSpecialBattle - 1) < 9) {
        angle = 0x3F00 - (s32)(z / 150.0f * 512.0f);
        if (angle < 0x3D00) {
            angle = 0x3D00;
        } else if (angle > 0x4100) {
            angle = 0x4100;
        }
        if (gSpecialBattle == 8) {
            angle += 0x200;
        }
    } else {
        angle = 0x2E00 - (s32)(z / 150.0f * 2048.0f);
        if (angle < 0x2600) {
            angle = 0x2600;
        } else if (angle > 0x3600) {
            angle = 0x3600;
        }
    }
    angle -= (u16)shot->pitch;
    camera->pitchStep = (camera->pitchStep + (s32)((f32)(angle - camera->pitchStep) * 0.05f)) / 4;
    angle = 0x8000 - (s32)(x / 150.0f * 4096.0f);
    if (angle < 0x7000) {
        angle = 0x7000;
    } else if (angle > 0x9000) {
        angle = 0x9000;
    }
    x = x - shot->target.x;
    z = z - shot->target.z;
    angle -= (u16)shot->yaw;
    camera->yawStep = (camera->yawStep + (s32)((f32)(angle - camera->yawStep) * 0.05f)) / 4;
    camera->targetStep.x = (camera->targetStep.x + (x - camera->targetStep.x) * 0.05f) * 0.25f;
    camera->targetStep.z = (camera->targetStep.z + (z - camera->targetStep.z) * 0.05f) * 0.25f;
    camera->target.x = shot->target.x + camera->targetStep.x;
    camera->pitch = shot->pitch + camera->pitchStep;
    camera->target.z = shot->target.z + camera->targetStep.z;
    camera->yaw = shot->yaw + camera->yawStep;
    camera->roll = 0;
    camera->distance = shot->distance + camera->distanceStep;
    if (gSpecialBattle != 4 && (u32)(gSpecialBattle - 1) < 9) {
        if (gSpecialBattle == 8) {
            camera->target.y = 250.0f;
        } else {
            camera->target.y = 200.0f;
        }
    } else {
        camera->target.y = 100.0f;
    }
}

/* One view of the whole fight, from a little to one side. */
void BtlCamProcOverviewInit(BattleCamera *camera, CameraShot *shot) {
    f32 x;
    f32 z;
    f32 far;
    s32 angle;

    if (shot->step == 0) {
        shot->step = 1;
        BtlCamCalcUnitsCentre(&x, &z, 0);
        far = BtlCamFarthestUnitDist(NULL, x, z);
        camera->distance = far + 320.0f;
        angle = 0x2E00 - (s32)(z / 150.0f * 2048.0f);
        if (angle < 0x2600) {
            angle = 0x2600;
        } else if (angle > 0x3600) {
            angle = 0x3600;
        }
        camera->pitch = angle;
        angle = 0x8000 - (s32)(x / 150.0f * 4096.0f);
        if (angle < 0x7000) {
            angle = 0x7000;
        } else if (angle > 0x9000) {
            angle = 0x9000;
        }
        camera->target.z = z;
        camera->yaw = angle;
        camera->target.x = x;
        camera->target.y = 100.0f;
        camera->roll = 0;
    }
}

/* Watches the actor from 640 away for 0x40 frames. */
void BtlCamProcWatchActor(BattleCamera *camera, CameraShot *shot) {
    NJS_VECTOR *position = &shot->actor->position;

    if (shot->step == 0) {
        camera->roll = 0;
        camera->target.x = shot->actor->position.x;
        camera->target.y = 100.0f;
        shot->timer = 0x40;
        camera->target.z = position->z;
        shot->step++;
    }
    if (shot->timer > 0) {
        shot->timer--;
    }
    camera->distance = 640.0f;
}

/* Frames the actor and the unit it aims at. */
void BtlCamProcActorAndTarget(BattleCamera *camera, CameraShot *shot) {
    Actor *actor;
    NJS_VECTOR *other;
    NJS_VECTOR *position;
    NJS_VECTOR *a;
    f32 distance;
    f32 ratio;
    f32 scale;
    f32 height;

    if (shot->step == 0) {
        actor = shot->actor;
        position = &actor->position;
        other = &btlUnits[actor->target].position;
        distance = njDistanceP2P(position, other);
        ratio = distance / 320.0f;
        camera->distance = distance * 0.5f + 640.0f;
        scale = ratio + 1.0f;
        camera->target.x = (other->x * ratio + actor->position.x) / scale;
        camera->target.z = (other->z * ratio + position->z) / scale;
        a = &UnitPartPosition(shot->actor->index, 1)->p;
        height = UnitPartPosition(shot->actor->target, 1)->p.y;
        camera->roll = 0;
        shot->step++;
        camera->target.y = (a->y + height) * 0.5f + 50.0f;
    }
}

/* Side on to the actor, from the side away from its target. */
void BtlCamProcSideOn(BattleCamera *camera, CameraShot *shot) {
    Actor *actor = shot->actor;
    NJS_VECTOR *position = &actor->position;
    NJS_VECTOR *other = &btlUnits[actor->target].position;
    f32 dz;
    f32 from;
    f32 to;
    s32 angle;

    if (shot->step == 0) {
        camera->roll = 0;
        camera->distance = 240.0f;
        shot->step++;
    }
    camera->target.x = actor->position.x;
    camera->target.y = UnitPartPosition(actor->index, 1)->p.y + 50.0f;
    camera->target.z = position->z;
    if (other->z < position->z) {
        camera->pitch = 0x38E3;
        camera->yaw = (s32)(ATAN2(other->x - actor->position.x, other->z - position->z) * 65536.0 / 6.283184);
    } else {
        camera->pitch = 0x471C;
        camera->yaw = (s32)(ATAN2(actor->position.x - other->x, position->z - other->z) * 65536.0 / 6.283184);
    }
}

void BtlCamProcFixed(BattleCamera *camera, CameraShot *shot) {
    camera->pitch = 0x2800;
    camera->distance = 1500.0f;
    camera->yaw = 0x8000;
    camera->target.x = 0.0f;
    camera->target.y = 0.0f;
    camera->target.z = 0.0f;
    camera->roll = 0;
}

/* Frames two units: the actor, and the one whose number shot->step holds. */
void BtlCamProcUnitPair(BattleCamera *camera, CameraShot *shot) {
    Actor *actor;
    NJS_VECTOR *position;
    NJS_VECTOR *other;

    if (shot->step == 0) {
        camera->target.y = 100.0f;
        shot->step = shot->actor->target + 0x100;
        camera->roll = 0;
    }
    actor = shot->actor;
    position = &actor->position;
    other = &btlUnits[shot->step & 0xF].position;
    camera->distance = njDistanceP2P(position, other) * 0.3f + 512.0f;
    camera->target.x = (other->x + actor->position.x) * 0.5f;
    camera->target.z = (other->z + position->z) * 0.5f;
}

/* Frames every unit in the fight. */
void BtlCamProcTargets(BattleCamera *camera, CameraShot *shot) {
    f32 min_x;
    f32 max_x;
    f32 min_z;
    f32 max_z;
    f32 height;
    f32 far;
    f32 h;
    f32 d;
    Actor *unit;
    u32 bit;
    u32 mask;
    Actor *other;

    if (shot->step == 0) {
        min_x = 99999.9f;
        min_z = 99999.9f;
        max_x = -99999.9f;
        max_z = -99999.9f;
        height = 0.0f;
        for (unit = &btlUnits[11], bit = 0x800; bit != 0; unit--, bit >>= 1) {
            if (btlUnitMask & bit) {
                if (unit->position.x < min_x) {
                    min_x = unit->position.x;
                }
                if (max_x < unit->position.x) {
                    max_x = unit->position.x;
                }
                if (unit->position.z < min_z) {
                    min_z = unit->position.z;
                }
                if (max_z < unit->position.z) {
                    max_z = unit->position.z;
                }
                h = BtlUnitTop(unit->index);
                if (height < h) {
                    height = h;
                }
            }
        }
        if (shot->actor->life == UNIT_COMMAND) {
            NJS_VECTOR *position = &shot->actor->position;

            if (position->x < min_x) {
                min_x = position->x;
            }
            if (max_x < position->x) {
                max_x = position->x;
            }
            if (position->z < min_z) {
                min_z = position->z;
            }
            if (max_z < position->z) {
                max_z = position->z;
            }
        }
        camera->target.y = height * 0.5f;
        camera->target.x = (min_x + max_x) * 0.5f;
        camera->target.z = (min_z + max_z) * 0.5f;
        far = 0.0f;
        
        for (other = &btlUnits[11], mask = 0x800; mask != 0; other--, mask >>= 1) {
            if (btlUnitMask & mask) {
                f32 dx = other->position.x - camera->target.x;
                f32 dz = other->position.z - camera->target.z;

                d = njSqrt(dx * dx + dz * dz);
                if (far < d) {
                    far = d;
                }
            }
        }
        if (shot->actor->life == UNIT_COMMAND) {
            f32 dx = shot->actor->position.x - camera->target.x;
            f32 dz = shot->actor->position.z - camera->target.z;

            d = njSqrt(dx * dx + dz * dz);
            if (far < d) {
                far = d;
            }
        }
        camera->distance = far + 512.0f;
        if (shot->actor->life != UNIT_COMMAND) {
            camera->pitch = 0x3400;
            camera->yaw = 0x8000;
            camera->roll = 0;
        }
        shot->step++;
    }
}

/* The view from behind a party member: turns after them once they face more
 * than a sixteenth of a turn away. */
void BtlCamProcBehindUnit(BattleCamera *camera, CameraShot *shot) {
    s32 delta;
    NJS_VECTOR *position;

    camera->distance = 256.0f;
    camera->target.y = 100.0f;
    position = &btlUnits[btlCameraShot.viewUnit].position;
    camera->target.x = position->x;
    camera->roll = 0;
    camera->target.z = position->z;
    camera->pitch = 0x4000;
    delta = (btlUnits[btlCameraShot.viewUnit].angle - shot->yaw) & 0xFFFF;
    if (delta >= 0x1001 && delta < 0xF000) {
        if (delta > 0x8000) {
            delta -= 0xF000;
        } else {
            delta -= 0x1000;
        }
        camera->yawStep = (camera->yawStep + (s32)((f32)(delta - camera->yawStep) * 0.05f)) / 4;
        camera->yaw = shot->yaw + camera->yawStep;
    }
}

/* lead, which also rolls the camera */
/* Camera shot: follows the unit in view from the side, catching up slowly. */
void BtlCamProcChaseUnit(BattleCamera *camera, CameraShot *shot) {
    NJS_VECTOR *position;
    NJS_VECTOR *start;
    f32 ox;
    f32 oz;
    f32 dx;

    if (shot->step < 2) {
        if (shot->step == 0) {
            shot->kind |= SHOT_POINTS;
            camera->eye.y = 200.0f;
            btlCamChaseVelX = btlCamChaseVelZ = 0.0f;
            btlCamChaseOfsX = 0.0f;
            shot->step = 1;
        }
        start = &btlUnits[btlCameraShot.viewUnit].position;
        camera->target.x = start->x;
        camera->target.y = start->y + 100.0f;
        camera->target.z = start->z;
        camera->eye.x = start->x * 0.7f;
        camera->eye.z = start->z + 800.0f;
        if (camera->duration == 0) {
            shot->step++;
        }
    } else {
        ox = (btlUnits[btlCameraShot.viewUnit].position.x * 0.7f) - camera->eye.x;
        oz = (btlUnits[btlCameraShot.viewUnit].position.z + 800.0f) - camera->eye.z;
        if (__builtin_fabsf(ox) < 100.0f) {
            if (btlCamChaseVelX > 0.0f) {
                btlCamChaseVelX -= 0.05f;
                if (btlCamChaseVelX < 0.0f) {
                    btlCamChaseVelX = 0.0f;
                }
            } else {
                btlCamChaseVelX += 0.05f;
                if (btlCamChaseVelX > 0.0f) {
                    btlCamChaseVelX = 0.0f;
                }
            }
        } else if (ox > 0.0f) {
            btlCamChaseVelX += 0.05f;
            if (btlCamChaseVelX > 2.0f) {
                btlCamChaseVelX = 2.0f;
            }
        } else {
            btlCamChaseVelX -= 0.05f;
            if (btlCamChaseVelX < (-2.0f)) {
                btlCamChaseVelX = -2.0f;
            }
        }
        if (__builtin_fabsf(oz) < 100.0f) {
            if (btlCamChaseVelZ > 0.0f) {
                btlCamChaseVelZ -= 0.05f;
                if (btlCamChaseVelZ < 0.0f) {
                    btlCamChaseVelZ = 0.0f;
                }
            } else {
                btlCamChaseVelZ += 0.05f;
                if (btlCamChaseVelZ > 0.0f) {
                    btlCamChaseVelZ = 0.0f;
                }
            }
        } else if (oz > 0.0f) {
            btlCamChaseVelZ += 0.05f;
            if (btlCamChaseVelZ > 4.0f) {
                btlCamChaseVelZ = 4.0f;
            }
        } else {
            btlCamChaseVelZ -= 0.05f;
            if (btlCamChaseVelZ < (-4.0f)) {
                btlCamChaseVelZ = -4.0f;
            }
        }
        camera->eye.x += btlCamChaseVelX;
        camera->eye.z += btlCamChaseVelZ;
        position = &btlUnits[btlCameraShot.viewUnit].position;
        dx = position->x - camera->target.x;
        if (__builtin_fabsf(dx) < 50.0f) {
            if (btlCamChaseOfsX > 0.0f) {
                btlCamChaseOfsX -= 1.0f;
                if (btlCamChaseOfsX < 0.0f) {
                    btlCamChaseOfsX = 0.0f;
                }
            } else {
                btlCamChaseOfsX += 1.0f;
                if (btlCamChaseOfsX > 0.0f) {
                    btlCamChaseOfsX = 0.0f;
                }
            }
        } else if (dx > 0.0f) {
            btlCamChaseOfsX += 6.0f;
            if (btlCamChaseOfsX > 150.0f) {
                btlCamChaseOfsX = 150.0f;
            }
        } else {
            btlCamChaseOfsX -= 6.0f;
            if (btlCamChaseOfsX < (-150.0f)) {
                btlCamChaseOfsX = -150.0f;
            }
        }
        camera->target.x += (dx + btlCamChaseOfsX) * 0.05f;
        camera->target.y = position->y + 100.0f;
        camera->target.z += (position->z - camera->target.z) * 0.05f;
    }
    camera->roll = (s32)(btlCamChaseOfsX * 5.0f);
}
