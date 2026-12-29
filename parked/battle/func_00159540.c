/* Parked: score 150. */
#include "common.h"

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
    void *model;
    void *motion;
    void *data;
    s32 pending;
} Load159540;
typedef struct  {
    u8 pad0[0x118];
    Load159540 *load;
    u8 pad11C[4];
    s32 *id;
} Actor159540;
extern void *btlReadBuffer;
extern s32 ArchiveReadAsync();
extern void *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *BtlChunkUnpackAlloc(void *);
extern void BattleFree(void *);

void func_00159540(Actor159540 *actor) {
    Load159540 *load = actor->load;
    s32 *id = actor->id;
    void *entry;
    s32 n;
    if (load->pending != 1) {
        return;
    }
    n = *id;
    if (n < 0x33) {
        n -= 1;
    } else {
        n -= 0x15;
    }
    if (ArchiveReadAsync(5, (n * 5) + 2, 0, actor) == 0) {
        return;
    }
    entry = PackEntry(btlReadBuffer, 0);
    load->model = BtlChunkUnpackAlloc(&entry);
    entry = PackEntry(btlReadBuffer, 2);
    if (entry != btlReadBuffer) {
        load->motion = BtlChunkUnpackAlloc(&entry);
    } else {
        load->motion = (void *) 0;
    }
    load->data = PackEntryCopy(btlReadBuffer, 1);
    BattleFree(btlReadBuffer);
    load->pending = 0;
}
