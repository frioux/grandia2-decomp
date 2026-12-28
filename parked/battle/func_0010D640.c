/* Parked: score 440. */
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

typedef struct Node0010D640 Node0010D640;
struct Node0010D640 {
    u8 pad0[8];
    Vec3f position;
    s32 angle[3];
    u8 pad20[0xC];
    Node0010D640 *child;
    Node0010D640 *sibling;
};
typedef struct  {
    Node0010D640 **held;
    s32 index;
    s32 target;
} Walk0010D640;

void func_0010D640(Walk0010D640 *walk, Node0010D640 **slot) {
    if (walk->index == walk->target) {
        Node0010D640 *old = *slot;
        Node0010D640 *node;
        Node0010D640 *next;
        Vec3f position;
        s32 angle[3];
        *slot = *walk->held;
        *walk->held = old;
        node = *slot;
        position.x = node->position.x;
        angle[0] = node->angle[0];
        position.y = node->position.y;
        angle[1] = node->angle[1];
        position.z = node->position.z;
        angle[2] = node->angle[2];
        node->position.x = old->position.x;
        node->angle[0] = old->angle[0];
        node->position.y = old->position.y;
        node->angle[1] = old->angle[1];
        do {
        }
        while (0);
        node->position.z = old->position.z;
        node->angle[2] = old->angle[2];
        old->position.x = position.x;
        old->position.y = position.y;
        old->position.z = position.z;
        while (0) {
            next = node->sibling;
        }
        node->sibling = old->sibling;
        old->angle[0] = angle[0];
        old->sibling = next;
        old->angle[1] = angle[1];
        old->angle[2] = angle[2];
    }
    if ((++walk->index) <= walk->target) {
        if ((*slot)->child != ((void *) 0)) {
            func_0010D640(walk, &(*slot)->child);
        }
        if ((walk->index <= walk->target) && ((*slot)->sibling != ((void *) 0))) {
            func_0010D640(walk, &(*slot)->sibling);
        }
    }
}
