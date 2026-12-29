#include "common.h"
#include "field_camera.h"
#include "slots.h"

typedef struct  {
    f32 unk0;
    f32 pitch;
    f32 yaw;
    f32 roll;
    u8 flags;
} S212908Preset;
typedef struct  {
    u8 pad0[4];
    s32 flags;
    u8 pad8[4];
    f32 turn;
    u8 pad10[0x14];
    f32 pitch;
    f32 yaw;
    f32 roll;
    f32 distance;
} S212908Room;
typedef struct  {
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} S212908Copy;
typedef struct {
    s32 unk0;
    union {
        S212908Copy copy;
        f32 scale;
    } u;
} S212908Block;

extern u8 *gFieldArgData;
extern s32 gFieldProgramArg;
extern s32 gCamZoomPresets[];
extern s32 gCamPitchLow;
extern s32 gCamPitchHigh;
extern u8 gCamTiltEnabled;
extern u8 gFieldDisplay[];
extern u8 gCamDefaultScreen[];
extern s32 camScrState;
extern s32 gCamLockFlags;
extern f32 gCamEntryYawOffset;
extern f32 gCamScreen;
extern S212908Room *FldCamConfigGet(void);
extern s16 FieldCamGetZoomMode(void);
extern void *MapEntranceGetCurrent(void);
extern void CamApply(FieldCamera *);
extern void CamScrApplyLimits(void);
extern void EvtSystemFlagSet(s32, s32, s32);

void CamRoomInit(void) {
    S212908Room *room;
    FieldCamera *camera;
    s32 *target;
    u8 *save;
    s32 saved[3];
    u32 kind;
    u8 *extra;
    save = gFieldArgData;
    room = FldCamConfigGet();
    if (gFieldProgramArg & 1) {
        saved[0] = *((s32 *) (save + 0x6C));
        saved[1] = *((s32 *) (save + 0x70));
        saved[2] = *((s32 *) (save + 0x74));
    }
    camera = CamGet();
    target = (s32 *) camera->eye;
    njInitCamera(target);
    kind = FieldCamGetZoomMode();
    if (kind < 5) {
        S212908Preset *preset = (S212908Preset *) (&gCamZoomPresets[kind * 5]);
        camera->dist = preset->unk0;
        gCamPitchLow = (preset->pitch * 65536.0) / 360.0;
        gCamPitchHigh = (preset->yaw * 65536.0) / 360.0;
        (*((void (**)(s32 *, s32)) njSetCameraAngleSlot))(target, (s32) ((preset->roll * 65536.0) / 360.0));
        gCamTiltEnabled = preset->flags & 1;
    }
    camera->flags = 8;
    camera->eye[2] = 2400.0f;
    camera->pitch = gCamPitchLow;
    camera->zoom = 1.0f;
    camera->eye[0] = 0;
    camera->eye[1] = 0;
    camera->lookAt[0] = 0;
    camera->lookAt[1] = 0;
    camera->lookAt[2] = 0;
    camera->yaw = 0;
    ((S212908Block *) gFieldDisplay)->u.copy = *((S212908Copy *) gCamDefaultScreen);
    *(f32 *) (gFieldDisplay + 4) = CamFovDistance(camera->fov);
    if (room->flags & 1) {
        gCamPitchLow = (room->pitch * 65536.0) / 360.0;
        gCamPitchHigh = ((room->pitch + 6.0f) * 65536.0) / 360.0;
        (*((void (**)(s32 *, s32)) njSetCameraAngleSlot))(target, 0xE38);
        CamSetFov(camera, room->distance);
        camera->pitch = gCamPitchLow;
        camera->yaw = (room->yaw * 65536.0) / 360.0;
        camera->zoom = room->roll;
        if (room->flags & 8) {
            gCamTiltEnabled = 1;
        } else {
            gCamTiltEnabled = 0;
        }
    } else {
        camera->yaw = ((gCamEntryYawOffset + room->turn) * 65536.0) / 360.0;
    }
    (*((void (**)(f32 *)) njSetScreenSlot))(&gCamScreen);
    (*((void (**)(s32 *, f32, f32)) njSetCameraDepthSlot))(target, -350.0f, -60000.0f);
    camera->unk60 = 0;
    camera->unk64 = 0;
    camera->unk68 = 0;
    CamApply(camera);
    extra = MapEntranceGetCurrent();
    if ((extra != 0) && (!((*((u16 *) (extra + 2))) & 1))) {
        camera->yaw = ((*((f32 *) (extra + 0x10))) * 65536.0) / 360.0;
    }
    if (gFieldProgramArg & 1) {
        camera->pitch = saved[0];
        camera->yaw = saved[1];
        camera->roll = saved[2];
    }
    CamScrApplyLimits();
    CamScrSaveCamera(1);
    camScrState = 0;
    EvtSystemFlagSet(0x18, 0, 0);
    EvtSystemFlagSet(0x18, 1, 0);
    gCamLockFlags = 0;
    CamPadTurnReset();
}
