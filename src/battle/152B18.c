/* A creature's hit reaction: it may shout back at its attacker, then shakes. */
#include "common.h"
#include "btl_actor.h"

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
    actor->nextEvents = flags;
    actor->events = flags;
    actor->last = start;
    actor->frame = start;
    ((Anim *)actor->motion) = anim;
    actor->end = (f32)frames - 1.0f;
}

void BtlChrStateHitGuard(Actor *actor) {
    Record *record = ((Record *)actor->data);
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
                actor->nextEvents = 0;
                actor->position.y = 0;
                actor->time = 0;
                actor->last = actor->end;
            case 1:
                if (actor->time >= 10) {
                actor->shake.x = actor->shake.y = actor->shake.z = 0.0f;
                actor->step++;
            } else {
                ShakeOffset(actor, (5.0f - (actor->time * 0.5f)) * ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(actor->angle), 0.0f, (5.0f - (actor->time * 0.5f)) * ((f32 (*)(s32)) (*((s32 *) 0x100598)))(actor->angle));
            }
                break;
            case 2:
                if (actor->frame == actor->last) {
                BtlUnitStateResume(actor);
            }
                break;
        }
    }
}
