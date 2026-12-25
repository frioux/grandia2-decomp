/* Parked: score 525. The disc zeroes frame and frame2 with swc1 and leaves the slot of
 * the branch after the conversion empty; ours uses sw zero. */
#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    s32 unk0;
    u32 frames;
} Animation;

typedef struct {
    u8 unk0[0x40];
    Animation *ready;
    Animation *act;
    u8 unk48[0x30];
    void *readyMotion;
} MemberData;

/* A record of the party's moves (SYS.AFS:7). */
typedef struct {
    u8 unk0[2];
    u8 name[0x12];
    s16 cost;
    u8 unk16[0xC];
    s16 recovery;
    u8 unk24[0x48];
} PartyMove;

typedef struct {
    s32 actor;
    u8 unk4[0x24];
    Animation *animation;
    s32 unk2C;
    void *motion;
    void *motion2;
    f32 frame;
    f32 unk3C;
    f32 frame2;
    f32 lastFrame;
    u8 unk48[0x30];
    s32 move;
    u8 unk7C[4];
    Vec home;
    Vec position;
    u8 unk98[0x28];
    s32 unkC0;
    s32 unkC4;
    f32 time;
    u8 unkCC[0x54];
    MemberData *data;
    u8 unk124[0x1C];
    s32 maxMp;
    s32 mp;
    u8 unk148[0x78];
    u32 flags;
} Object;

extern PartyMove *gPartyMoves;
extern s32 D_00164ACC;
extern f32 D_00166028[];
extern f32 D_00166158[];
extern void func_0011A2C8(Object *object, s32 command);
extern void func_00123488(Object *object, s32 b, s32 c, f32 d);
extern void func_0011A370(Object *object);
extern void MessageShow(u8 *text, s32 length, s32 frames);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);

static inline void SetAnimation(Object *object, Animation *animation, void *motion, f32 start) {
    object->frame = start;
    object->animation = animation;
    object->motion2 = motion;
    object->motion = motion;
    object->frame2 = start;
    object->lastFrame = animation->frames - 1.0f;
}

/* Starts a party move that the member's module performs: pays for it and calls
 * out its name. */
s32 func_001564E8(Object *object) {
    PartyMove *move = &gPartyMoves[object->move];

    if (D_00164ACC <= 0) {
        object->position = object->home;
        func_0011A2C8(object, 0x83);
        return 0;
    }
    if ((object->flags & 0x40) && object->move != 0x65) {
        object->unkC0 = 1;
        object->time = move->recovery * 0.0001f - D_00166158[object->actor];
        func_0011A2C8(object, 0x80);
        object->position = object->home;
        return 0;
    }
    object->mp -= (s32)(*(f32 (**)(f32))0x10193C)(move->cost * D_00166028[object->actor] + 0.001f);
    if (object->mp < 0) {
        object->mp = 0;
    } else if (object->maxMp < object->mp) {
        object->mp = object->maxMp;
    }
    func_0011A370(object);
    MessageShow(move->name, 0x12, 0xB4);
    func_00123488(object, 1, 0x20, 0.25f);
    SoundSetVolume(0x7E, 0xE0, 0xF5);
    if (object->animation != object->data->ready && object->animation != object->data->act) {
        SetAnimation(object, object->data->ready, object->data->readyMotion, 0.0f);
    }
    return 1;
}
