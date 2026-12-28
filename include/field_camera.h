/* The field camera and the scripts that move it (src/field/2112B0.c to
 * 213D58.c). Angles held as integers count 0x10000 to the turn. */
#ifndef FIELD_CAMERA_H
#define FIELD_CAMERA_H

#include "common.h"

typedef struct {
    u16 flags;          /* bit 0: the pad does not turn it */
    u16 pad2;
    f32 eye[3];
    u8 pad10[0xC];
    s32 roll;
    s32 fov;
    f32 clipNear;
    f32 clipFar;
    u8 pad2C[0x18];
    f32 lookAt[3];
    f32 dist;
    s32 pitch;
    s32 yaw;
    f32 zoom;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    u8 pad6C[4];
} FieldCamera;

/* a value moving from start to end over a number of frames */
typedef struct {
    f32 start;
    f32 end;
    s32 total;          /* frames */
    s32 period;         /* frames between changes */
    s32 mode;           /* the curve */
    f32 delta;          /* end - start */
    s32 active;
    s32 count;          /* frames so far */
    s32 timer;          /* frames until the next change */
    f32 cur;            /* distance covered */
} CamScrInterp;

/* the script words that describe an interpolation */
typedef struct {
    s32 op;
    s32 from;
    s32 to;
    s32 total;
    s32 period;
    s32 mode;
    s32 turnDir;        /* turns only, 0 the short way, 1 up, 2 down */
} CamScrInterpCmd;

/* in place of a value's float bits in a script */
#define CAM_SCR_KEEP 0x7FFFFFFF         /* leave as it is / start here */
#define CAM_SCR_KEEP2 0x7FFFFFFE        /* the same, in turn commands */
#define CAM_SCR_PLAYER 0x7FFFFFFD       /* the party leader's */
#define CAM_SCR_SAVESTART 0x7FFFFFFB    /* as saved when the script began */
#define CAM_SCR_SAVEMAP 0x7FFFFFFA      /* as saved on entering the room */

/* the parts of a controller's state (gFieldPad) the camera reads */
typedef struct {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u8 pad10[8];
    u16 pressureL;      /* how hard the two shoulder buttons are pressed */
    u16 pressureR;
    s16 stickX;         /* the right stick */
    s16 stickY;
} CamPad;

#define CAM_PAD_STICK 0x200             /* in held, the stick has moved */

/* the camera, and the two saved copies CamScrSaveCamera makes */
extern FieldCamera D_00239DB8;
extern FieldCamera D_248F98;
extern FieldCamera D_249008;

extern f32 CamScrArgFloat(s32 bits);
extern f32 CamWrapAngle180(f32 degrees);
extern void CamSetFov(FieldCamera *camera, f32 degrees);
extern FieldCamera *CamGet(void);
extern f32 CamFovDistance(s32 fov);
extern void CamScrSaveCamera(s32 which);
extern void CamScrUpdate(void);
extern void CamScrReset(void *camera);
extern void CamScrSetMove(FieldCamera *camera, s32 axis, s32 value);
extern void CamScrSetPos(FieldCamera *camera, s32 axis, s32 value);
extern void CamScrSetTurn(FieldCamera *camera, s32 axis, s32 value);
extern void CamScrSetClip(FieldCamera *camera, s32 axis, s32 value);
extern void CamScrMoveInterpStart(CamScrInterp *interp, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
extern void CamScrTurnInterpStart(CamScrInterp *interp, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
extern void CamScrPosInterpStart(CamScrInterp *interp, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
extern void CamScrZoomInterpStart(CamScrInterp *interp, CamScrInterpCmd *cmd, FieldCamera *camera);
extern void CamScrPersInterpStart(CamScrInterp *interp, CamScrInterpCmd *cmd, FieldCamera *camera);
extern void CamScrLengthInterpStart(CamScrInterp *interp, CamScrInterpCmd *cmd, FieldCamera *camera);
extern f32 CamScrInterpStep(CamScrInterp *interp);
extern void CamLockSet(s32 bit, s32 on);
extern void CamPadTurn(CamPad *pad, FieldCamera *camera);
extern void CamPadTilt(CamPad *pad, FieldCamera *camera);
extern void CamPadZoom(CamPad *pad, FieldCamera *camera);
extern void CamPadTurnReset(void);
extern void CamTiltStep(CamPad *pad, FieldCamera *camera);
extern void CamZoomStep(FieldCamera *camera);
extern s32 CamTiltModeGet(void);
extern void CamTiltModeSet(void);

/* the paths a map's scripts move things along: eight short and eight long */
typedef struct {
    f32 x[64];
    f32 y[64];
    f32 z[64];
} MapPathSmall;

typedef struct {
    f32 x[0x220];
    f32 y[0x220];
    f32 z[0x220];
} MapPathBig;

typedef struct {
    f32 x[20];
    f32 y[20];
    f32 z[20];
    f32 e[20];
    f32 c[20];
    f32 px[0x220];
    f32 py[0x220];
    f32 pz[0x220];
    MapPathSmall small[8];
    MapPathBig big[8];
    s16 smallUsed[8];
    s16 bigUsed[8];
} MapPathWork;

extern MapPathWork *D_002390EC;

/* a camera point following one of them, x/y/z added */
typedef struct {
    s16 type;           /* 0 a short path, 1 a long one */
    s16 idx;
    s32 count;
    f32 x;
    f32 y;
    f32 z;
    s32 active;
    s16 frame;
} CamScrPath;

extern void CamScrPathStart(CamScrPath *path, s16 id);

#endif
