/* A creature's hit reaction: it may shout back at its attacker, then shakes. */
#include "common.h"

typedef struct  {
    u8 unk0[4];
    u32 length;
} Anim;
typedef struct  {
    u8 unk0[0x54];
    Anim *anim;
    u8 unk58[0x34];
    s32 loop;
} Record;
typedef struct  {
    s32 index;
    u8 unk4[0x24];
    Anim *anim;
    u8 unk2C[4];
    s32 loop;
    s32 loopStart;
    f32 frame;
    u8 unk3C[4];
    f32 end;
    f32 last;
    u8 unk48[4];
    s32 timer;
    s32 state;
    s32 step;
    u8 unk58[0x2C];
    s32 unk84;
    u8 unk88[0x10];
    f32 offset[3];
    u8 unkA4[4];
    s32 angle;
    u8 unkAC[0x74];
    Record *record;
    u8 unk124[0x130];
} Actor;
extern Actor btlUnits[];
extern f32 btlUnitCounterChance[];
extern s32 btlUnitPendingReflect[];
extern s32 btlActingUnit;
extern void BtlUnitChangeHp(Actor *, s32, s32);
extern void BtlUnitStateResume(Actor *);
extern void ShakeOffset(Actor *, f32, f32, f32);

static inline void SetMotion(Actor *actor, Anim *anim, s32 flags, f32 start) {
    u32 frames = anim->length;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->loopStart = flags;
    actor->loop = flags;
    actor->end = start;
    actor->frame = start;
    actor->anim = anim;
    actor->last = (f32)frames - 1.0f;
}

void BtlChrStateHitGuard(Actor *actor) {
    Record *record = actor->record;
    if (actor->state == 0) {
        switch (actor->step) {
            case 0:
                if (btlUnitPendingReflect[actor->index] > 0) {
                if (((btlUnitCounterChance[actor->index] > 0.0f) && (btlUnitCounterChance[actor->index] >= (((s32 (*)(void)) (*((s32 *) 0x101970)))() * 0.000030517578f))) && (btlActingUnit == 0xC)) {
                    s32 mark = btlUnitPendingReflect[actor->index];
                    BtlUnitChangeHp(&btlUnits[mark >> 16], (s32) ((mark & 0xFFFF) * 0.1f), 1);
                }
                btlUnitPendingReflect[actor->index] = 0;
            }
                SetMotion(actor, record->anim, record->loop, 0.0f);
                actor->step++;
                actor->loopStart = 0;
                actor->unk84 = 0;
                actor->timer = 0;
                actor->end = actor->last;
            case 1:
                if (actor->timer >= 10) {
                actor->offset[0] = actor->offset[1] = actor->offset[2] = 0.0f;
                actor->step++;
            } else {
                ShakeOffset(actor, (5.0f - (actor->timer * 0.5f)) * ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(actor->angle), 0.0f, (5.0f - (actor->timer * 0.5f)) * ((f32 (*)(s32)) (*((s32 *) 0x100598)))(actor->angle));
            }
                break;
            case 2:
                if (actor->frame == actor->end) {
                BtlUnitStateResume(actor);
            }
                break;
        }
    }
}
