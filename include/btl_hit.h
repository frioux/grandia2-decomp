/* Blows: what they do to a unit (src/battle/hit.c, hit_calc.c). */
#ifndef BTL_HIT_H
#define BTL_HIT_H

#include "btl_unit.h"

/* Hit.flags: the kind of the blow (HIT_...) in the low four bits, and */
#define HIT_KIND 0xF
#define HIT_CANCEL 0x100    /* stops the target's preparation */
#define HIT_COUNTER 0x200   /* the target was open to it */
#define HIT_GUARDED 0x400
#define HIT_CANCEL_FAILED 0x800
#define HIT_WEAK 0x1000     /* it found the target's weakness */
#define HIT_RESISTED 0x2000
#define HIT_ABSORBS 0x4000

/* Hit.state besides the UNIT_... states of the target */
#define HIT_NO_DAMAGE 0x45

/* Hit.damage when there is none to show */
#define HIT_SILENT -2
#define HIT_GAUGE_ONLY -1

/* one blow of an action */
typedef struct {
    Actor *attacker;
    Actor *target;          /* +0x4 */
    s32 angle;              /* +0x8: which way it comes */
    s32 damage;             /* +0xC */
    s32 state;              /* +0x10: the target's next: UNIT_HIT... */
    s32 ipDamage;           /* +0x14 */
    s32 ipCancel;           /* +0x18 */
    f32 knockBack;          /* +0x1C */
    s32 flags;              /* +0x20: HIT_... */
    s32 boosts[4];          /* +0x24 */
    f32 ailmentRate;        /* +0x34 */
    s32 ailments;           /* +0x38 */
    s32 element;            /* +0x3C: -1 none */
    s32 exact;              /* +0x40: no chance in the damage */
    s32 useEffect;          /* +0x44 */
    s32 unk48[2];
} Hit;

/* flags of UnitHitReaction and BtlUnitChangeHp; the spark's kind and 1 in 0xFF00 */
#define REACT_SHOW 1
#define REACT_GAUGE 2
#define REACT_ANY_WEIGHT 4
#define HP_SHOW_NUMBER 1
#define HP_NO_SPARK 2
#define HP_BURST 4

extern void BtlUnitApplyDamage(Actor *unit, s32 damage, s32 ipDamage, s32 ipCancel);
extern s32 UnitStatusApply(Actor *unit, s32 ailments);
extern void BtlUnitHitReact(Actor *unit, s32 angle, f32 power, s32 state);
extern void BtlHitShowEffect(Hit *hit);
extern void BtlHitStoreActionDamage(Actor *attacker, Actor *target);
extern void BtlHitResolve(Actor *attacker, Actor *target, s32 angle);
extern void BtlUnitHitAreaTargets(Actor *attacker, void (*reaction)());
extern void BtlUnitSetReactionHandler(Actor *unit, void (*reaction)());
extern void UnitHitReaction(Actor *unit, s32 angle, f32 power, s32 flags);
extern void BtlUnitChangeHp(Actor *unit, s32 damage, s32 flags);
extern void BtlUnitStateResume(Actor *unit);
extern void BtlHitCalc(Hit *hit);

extern s32 SePlay(s32 sound, NJS_VECTOR *position);

#endif
