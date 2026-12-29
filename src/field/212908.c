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

extern u8 *D_0023A3A0;
extern s32 D_0023A3A4;
extern s32 D_0023AE70[];
extern s32 D_0024931C;
extern s32 D_00249320;
extern u8 D_002397FE;
extern u8 D_00239E28[];
extern u8 D_0023AEE0[];
extern s32 camScrState;
extern s32 D_00249368;
extern f32 D_0023AF0C;
extern f32 D_00239E2C;
extern S212908Room *FldCamConfigGet(void);
extern s16 FieldCamGetZoomMode(void);
extern void *MapEntranceGetCurrent(void);
extern void func_00213360(FieldCamera *);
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
    save = D_0023A3A0;
    room = FldCamConfigGet();
    if (D_0023A3A4 & 1) {
        saved[0] = *((s32 *) (save + 0x6C));
        saved[1] = *((s32 *) (save + 0x70));
        saved[2] = *((s32 *) (save + 0x74));
    }
    camera = CamGet();
    target = (s32 *) camera->eye;
    njInitCamera(target);
    kind = FieldCamGetZoomMode();
    if (kind < 5) {
        S212908Preset *preset = (S212908Preset *) (&D_0023AE70[kind * 5]);
        camera->dist = preset->unk0;
        D_0024931C = (preset->pitch * 65536.0) / 360.0;
        D_00249320 = (preset->yaw * 65536.0) / 360.0;
        (*((void (**)(s32 *, s32)) njSetCameraAngleSlot))(target, (s32) ((preset->roll * 65536.0) / 360.0));
        D_002397FE = preset->flags & 1;
    }
    camera->flags = 8;
    camera->eye[2] = 2400.0f;
    camera->pitch = D_0024931C;
    camera->zoom = 1.0f;
    camera->eye[0] = 0;
    camera->eye[1] = 0;
    camera->lookAt[0] = 0;
    camera->lookAt[1] = 0;
    camera->lookAt[2] = 0;
    camera->yaw = 0;
    ((S212908Block *) D_00239E28)->u.copy = *((S212908Copy *) D_0023AEE0);
    *(f32 *) (D_00239E28 + 4) = CamFovDistance(camera->fov);
    if (room->flags & 1) {
        D_0024931C = (room->pitch * 65536.0) / 360.0;
        D_00249320 = ((room->pitch + 6.0f) * 65536.0) / 360.0;
        (*((void (**)(s32 *, s32)) njSetCameraAngleSlot))(target, 0xE38);
        CamSetFov(camera, room->distance);
        camera->pitch = D_0024931C;
        camera->yaw = (room->yaw * 65536.0) / 360.0;
        camera->zoom = room->roll;
        if (room->flags & 8) {
            D_002397FE = 1;
        } else {
            D_002397FE = 0;
        }
    } else {
        camera->yaw = ((D_0023AF0C + room->turn) * 65536.0) / 360.0;
    }
    (*((void (**)(f32 *)) njSetScreenSlot))(&D_00239E2C);
    (*((void (**)(s32 *, f32, f32)) njSetCameraDepthSlot))(target, -350.0f, -60000.0f);
    camera->unk60 = 0;
    camera->unk64 = 0;
    camera->unk68 = 0;
    func_00213360(camera);
    extra = MapEntranceGetCurrent();
    if ((extra != 0) && (!((*((u16 *) (extra + 2))) & 1))) {
        camera->yaw = ((*((f32 *) (extra + 0x10))) * 65536.0) / 360.0;
    }
    if (D_0023A3A4 & 1) {
        camera->pitch = saved[0];
        camera->yaw = saved[1];
        camera->roll = saved[2];
    }
    CamScrApplyLimits();
    CamScrSaveCamera(1);
    camScrState = 0;
    EvtSystemFlagSet(0x18, 0, 0);
    EvtSystemFlagSet(0x18, 1, 0);
    D_00249368 = 0;
    CamPadTurnReset();
}
