/* The battle's camera (src/battle/camera.c): the director's shot, the move
 * from one view to the next, the shake, and the view made of them. */
#ifndef BTL_CAMERA_H
#define BTL_CAMERA_H

#include "btl_actor.h"

typedef struct BattleCamera BattleCamera;
typedef struct CameraShot CameraShot;

typedef void (*CameraProc)(BattleCamera *camera, CameraShot *shot);

/* The move in progress: from one view to another over `duration` frames; the
 * shot's function sets the view to end at. Angles are 0x10000 to the turn. */
struct BattleCamera {
    s32 time;               /* +0x0: frames left */
    s32 duration;
    CameraProc proc;
    NJS_VECTOR fromTarget;  /* +0xC */
    NJS_VECTOR fromEye;     /* +0x18 */
    s32 fromPitch;          /* +0x24 */
    s32 fromYaw;
    s32 fromRoll;
    f32 fromDistance;
    NJS_VECTOR target;      /* +0x34: the point looked at */
    NJS_VECTOR eye;         /* +0x40 */
    s32 pitch;              /* +0x4C */
    s32 yaw;
    s32 roll;
    f32 distance;           /* +0x58 */
    /* the steps of a shot that follows the fight, kept between frames */
    NJS_VECTOR targetStep;  /* +0x5C */
    NJS_VECTOR eyeStep;     /* +0x68 */
    s32 pitchStep;          /* +0x74 */
    s32 yawStep;
    s32 rollStep;
    f32 distanceStep;       /* +0x80 */
};

/* CameraShot.kind */
#define SHOT_KIND 0xFFF         /* the argument of CameraStart */
#define SHOT_FROM_EYE 0x1000    /* the eye and the angles are given */
#define SHOT_POINTS 0x2000      /* the eye and the target are; else target and angles */

/* kinds of shot */
#define SHOT_CUSTOM 0           /* the function given to CameraStart */
#define SHOT_VIEW 1             /* the view the player chose */
#define SHOT_WATCH 2
#define SHOT_ACTOR_TARGET 3
#define SHOT_SIDE 4
#define SHOT_PAIR 5
#define SHOT_FIXED 6
#define SHOT_OVERVIEW 7
#define SHOT_TARGETS 8

/* The camera director: which shot runs, and the view as it is. */
struct CameraShot {
    s32 kind;               /* +0x0: SHOT_... */
    s32 timer;
    s32 step;               /* +0x8: 0 on the first frame of the shot */
    Actor *actor;           /* +0xC */
    s32 unk10;
    NJS_VECTOR target;      /* +0x14 */
    NJS_VECTOR eye;         /* +0x20 */
    s32 pitch;              /* +0x2C */
    s32 yaw;
    s32 roll;
    f32 distance;           /* +0x38 */
    s32 fov;                /* +0x3C */
    f32 fovScale;           /* +0x40: BtlCamFovScale's, by which the distance grows */
    s32 view;               /* +0x44: the view the player chose, 0 to 3 */
    s32 viewUnit;           /* +0x48: the party member it follows */
};

/* The shake: a noise between two strengths over some frames. */
typedef struct {
    s32 mode;               /* 0 none, 1 the eye, 2 the screen's middle */
    s32 time;
    s32 duration;
    f32 from;               /* +0xC */
    f32 to;
    f32 fromNoise;          /* +0x14 */
    f32 toNoise;
    f32 offset;             /* +0x1C */
    f32 previous;
    f32 movieX;             /* +0x24: where the movie is on the screen */
    f32 movieY;
} CameraShake;

/* Ninja's camera */
typedef struct {
    NJS_VECTOR p;           /* where it is */
    NJS_VECTOR v;           /* what it looks along */
    s32 roll;               /* +0x18 */
    s32 ang;                /* +0x1C: the field of view */
    NJS_VECTOR n1, n2;      /* +0x20: Ninja's own */
} CameraView;

/* A camera's motion: frames, in an NJS_MOTION */
typedef struct {
    void *data;
    s32 frames;             /* +0x4 */
} CameraMotion;

/* CameraMove.mode */
#define CAM_MOTION_EYE 0    /* the motion's place turned round the origin */
#define CAM_MOTION_TARGET 1 /* looks at the point its line of sight ends at */
#define CAM_MOTION_AS_IS 2

/* A camera that a motion drives, turned and shifted. */
typedef struct {
    void *model;
    CameraMotion *motion;   /* +0x4 */
    f32 speed;              /* +0x8 */
    f32 frame;
    NJS_VECTOR offset;      /* +0x10 */
    f32 zoom;               /* +0x1C: along the line of sight */
    f32 distance;           /* +0x20: instead of the motion's when above 0 */
    s32 pitch;              /* +0x24 */
    s32 yaw;
    s32 roll;
    s32 mode;               /* +0x30: CAM_MOTION_... */
} CameraMove;

extern CameraShot btlCameraShot;
extern BattleCamera btlCamera;
extern CameraShake btlCameraShake;
extern CameraView btlCameraView;
extern CameraMove btlCamMotion;
extern s32 btlCameraFacingYaw;  /* towards the camera, for who turns to it */

extern void BtlCamInit(void);
extern f32 BtlCamFovScale(void);
extern void CameraStart(s32 kind, s32 time, Actor *actor, CameraProc proc);
extern void BtlCamMotionStart(void *model, CameraMotion *motion, s32 time);
extern void BtlCamProcMotion(BattleCamera *camera, CameraShot *shot);
extern void BtlCamViewInput(void);
extern void BtlCamShakeStart(s32 time, f32 from, f32 to, f32 fromNoise, f32 toNoise, s32 screen);
extern void BtlCamShakeSetMoviePos(f32 x, f32 y);
extern void BtlCamUpdate(void);
extern void BtlCamCalcUnitsCentre(f32 *x, f32 *z, s32 weighted);
extern f32 BtlCamFarthestUnitDist(s32 *index, f32 x, f32 z);
extern void BtlCamProcOverviewInit(BattleCamera *camera, CameraShot *shot);
extern void BtlCamProcWatchActor(BattleCamera *camera, CameraShot *shot);

#endif
