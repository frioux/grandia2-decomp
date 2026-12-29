/* Parked: score 300. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} SdPlayRequest;
typedef struct  {
    s32 handle;
    s32 sound;
    f32 position[3];
} SdPlayAtRequest;
typedef struct  {
    s32 handle;
    s32 volume;
    s32 time;
} SdVolumeRequest;
typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
} SdStreamRequest;
typedef struct  {
    s32 unk0;
    s32 bank;
    void *data;
    s32 unkC;
} SdBankRequest;
typedef struct  {
    u32 id;
    s32 gone;
    u8 pad8[0x40];
    s32 state;
    u8 pad4C[0xC];
    u32 target;
    u8 pad5C[0x24];
    f32 position[3];
    u8 pad8C[0x1C];
    s32 facing;
    u8 padAC[0x14];
    s32 action;
    u8 padC4[4];
    f32 gauge;
    u8 padCC[0x254 - 0xCC];
} BattleUnit;
extern BattleUnit btlUnits[];
extern u32 btlUnitMask;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct BattleCamera BattleCamera;
typedef struct CameraShot CameraShot;
struct BattleCamera {
    s32 time;
    s32 duration;
    void (*shot)(BattleCamera *, CameraShot *);
    Vec3f from;
    Vec3f from_offset;
    s32 from_pitch;
    s32 from_yaw;
    s32 from_roll;
    f32 from_distance;
    f32 x;
    f32 y;
    f32 z;
    Vec3f offset;
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    Vec3f smooth_offset;
    u8 pad68[0xC];
    s32 smooth_pitch;
    s32 smooth_yaw;
    s32 unk7C;
    f32 smooth_distance;
};
struct CameraShot {
    s32 kind;
    s32 timer;
    s32 step;
    BattleUnit *actor;
    s32 unk10;
    Vec3f target;
    Vec3f offset;
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    s32 fov;
    f32 unk40;
    s32 view;
    s32 view_unit;
};
extern CameraShot btlCameraShot;
extern BattleCamera btlCamera;

typedef struct  {
    u8 name[0x50];
} Item147FB0;
typedef struct  {
    s32 unk0;
    s32 item;
} Drop147FB0;
typedef struct  {
    u8 pad0[0x10];
    Drop147FB0 drops[8];
} Results147FB0;
typedef struct  {
    u8 pad0[0xD4];
    u8 lines[13][0xC];
    u8 *cursor;
    s32 count;
} Screen147FB0;
extern Screen147FB0 *D_001708FC;
extern Item147FB0 *gItems;
extern Results147FB0 btlReward;
extern u8 D_0016AB40[5][0x12];
extern void TextRender(void *, s32, s32);

void func_00147FB0(void) {
    s32 header[0xc];
    Screen147FB0 *screen = D_001708FC;
    void *image;
    u8 *line;
    s32 i;
    line = screen->lines[0];
    image = ((void *(*)(s32)) (*((s32 *) 0x1017A8)))(0x4000);
    *((s32 *) image) = 0;
    ((void (*)(s32 *, void *, s32, s32, s32)) (*((s32 *) 0x100A18)))(header, image, 0x8902, 0x100, 0x20);
    screen->cursor = line;
    screen->count = 13;
    i = 13;
    for (; i > 0; i--) {
        ((void (*)()) (*((s32 *) 0x100A20)))(line, header, i + 0x120);
        line += 0xC;
    }
    ((void (*)()) (*((s32 *) 0x10077C)))(&screen->cursor, 0);
    ((s32 (**)(void *)) memFreeSlot)[0](image);
    ((s32 (*)(u8 **)) (*((s32 *) 0x100A14)))(&screen->cursor);
    for (i = 0; (i < 8) && (btlReward.drops[i].unk0 != 0); i++) {
        do {
        }
        while (0);
        TextRender(&gItems[btlReward.drops[i].item], i, 0x112);
    }
    for (i = 0; i < 5; i++) {
        TextRender(D_0016AB40[i], i + 8, 0x112);
    }
}
