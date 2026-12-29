/* score 130 - delay slot order of the flag store and the light scale store */
#include "common.h"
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
    s16 unk0;
    u8 pad2[2];
    s32 unk4;
    s32 unk8;
    f32 unkC;
    u8 pad10[0xC];
    s32 height;
    s32 unk20;
    u8 pad24[0x20];
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    f32 unk50;
    s32 pitch;
    s32 angle;
    f32 distance;
    s32 unk60;
    s32 unk64;
    s32 unk68;
} S212908Camera;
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
extern S212908Room *func_001FCDD8(void);
extern s16 func_001FCDE8(void);
extern S212908Camera *func_00212DB8(void);
extern f32 func_00212F00(s32);
extern void func_00212358(S212908Camera *, f32);
extern void *MapEntranceGetCurrent(void);
extern void func_00213360(S212908Camera *);
extern void func_00213F30(void);
extern void func_002125C8(s32);
extern void EvtSystemFlagSet(s32, s32, s32);
extern void func_00213218(void);

void func_00212908(void) {
    S212908Room *room;
    S212908Camera *camera;
    s32 *target;
    u8 *save;
    s32 saved[3];
    u32 kind;
    u8 *extra;
    save = D_0023A3A0;
    room = func_001FCDD8();
    if (D_0023A3A4 & 1) {
        saved[0] = *((s32 *) (save + 0x6C));
        saved[1] = *((s32 *) (save + 0x70));
        saved[2] = *((s32 *) (save + 0x74));
    }
    camera = func_00212DB8();
    target = &camera->unk4;
    njInitCamera(target);
    kind = func_001FCDE8();
    if (kind < 5) {
        S212908Preset *preset = (S212908Preset *) (&D_0023AE70[kind * 5]);
        camera->unk50 = preset->unk0;
        D_0024931C = (preset->pitch * 65536.0) / 360.0;
        D_00249320 = (preset->yaw * 65536.0) / 360.0;
        (*((void (**)(s32 *, s32)) njSetCameraAngleSlot))(target, (s32) ((preset->roll * 65536.0) / 360.0));
        D_002397FE = preset->flags & 1;
    }
    camera->unk0 = 8;
    camera->unkC = 2400.0f;
    camera->pitch = D_0024931C;
    camera->distance = 1.0f;
    camera->unk4 = 0;
    camera->unk8 = 0;
    camera->unk44 = 0;
    camera->unk48 = 0;
    camera->unk4C = 0;
    camera->angle = 0;
    ((S212908Block *) D_00239E28)->u.copy = *((S212908Copy *) D_0023AEE0);
    ((S212908Block *) D_00239E28)->u.scale = func_00212F00(camera->unk20);
    if (room->flags & 1) {
        D_0024931C = (room->pitch * 65536.0) / 360.0;
        D_00249320 = ((room->pitch + 6.0f) * 65536.0) / 360.0;
        (*((void (**)(s32 *, s32)) njSetCameraAngleSlot))(target, 0xE38);
        func_00212358(camera, room->distance);
        camera->pitch = D_0024931C;
        camera->angle = (room->yaw * 65536.0) / 360.0;
        camera->distance = room->roll;
        if (room->flags & 8) {
            D_002397FE = 1;
        } else {
            D_002397FE = 0;
        }
    } else {
        camera->angle = ((D_0023AF0C + room->turn) * 65536.0) / 360.0;
    }
    (*((void (**)(f32 *)) njSetScreenSlot))(&D_00239E2C);
    (*((void (**)(s32 *, f32, f32)) njSetCameraDepthSlot))(target, -350.0f, -60000.0f);
    camera->unk60 = 0;
    camera->unk64 = 0;
    camera->unk68 = 0;
    func_00213360(camera);
    extra = MapEntranceGetCurrent();
    if ((extra != 0) && (!((*((u16 *) (extra + 2))) & 1))) {
        camera->angle = ((*((f32 *) (extra + 0x10))) * 65536.0) / 360.0;
    }
    if (D_0023A3A4 & 1) {
        camera->pitch = saved[0];
        camera->angle = saved[1];
        camera->height = saved[2];
    }
    func_00213F30();
    func_002125C8(1);
    camScrState = 0;
    EvtSystemFlagSet(0x18, 0, 0);
    EvtSystemFlagSet(0x18, 1, 0);
    D_00249368 = 0;
    func_00213218();
}
