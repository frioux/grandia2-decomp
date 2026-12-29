/* Parked: score 2055. Marked-range list upkeep; the control flow is right, the two searches are shaped differently. */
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
    s32 value;
    u8 pad4[8];
    s32 mode;
    s32 list;
} Range11BB70;
typedef struct  {
    s32 flags;
    s32 active;
} Node11BB70;
typedef struct  {
    s32 values[16];
    Node11BB70 *nodes[16];
} List11BB70;
extern List11BB70 btlPartDispTable[];
extern s32 btlPartDispCount[];

void UnitHiddenNodeSet(Range11BB70 *range, Node11BB70 *node) {
    s32 i;
    s32 found;
    if (node->active != 0) {
        s32 index = range->list;
        s32 *p = btlPartDispTable[index].values;
        if (btlPartDispCount[index] > 0) {
            found = 0;
            do {
            }
            while (0);
            for (i = 0; i < 16; i++, p++) {
                if ((*p) == range->value) {
                    found = 1;
                    break;
                }
            }
        } else {
            found = 0;
        }
        if (!found) {
            p = btlPartDispTable[range->list].values;
            for (i = 0; i < 16; i++, p++) {
                if ((*p) == 0) {
                    found = 1;
                    break;
                }
            }
            do {
            }
            while (0);
            if (found) {
                btlPartDispTable[range->list].nodes[i] = node;
                if ((!(node->flags & 8)) ? (range->mode != 1) : (range->mode != 0)) {
                    *p = range->value;
                    btlPartDispCount[range->list]++;
                }
            }
        } else {
            do {
            }
            while (0);
            if ((!(node->flags & 8)) ? (range->mode != 0) : (range->mode != 1)) {
                *p = 0;
                btlPartDispCount[range->list]--;
            }
        }
    }
    range->value++;
}
