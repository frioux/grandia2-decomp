#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

extern void BtlUnitSetState(void *, s32);
extern void FxTraceStopAll(s32, f32);
extern s32 btlActingUnit[];
extern s32 btlUnitCryDelay;

void BtlUnitHitReact(void *arg0, s32 arg1, s32 arg2, f32 fparg0) {
    f32 var_f12;
    f32 var_f1;
    s32 temp_a1;
    var_f12 = fparg0;
    if (!((*((s32 *) (((u8 *) arg0) + 0x64))) & 2)) {
        *((s32 *) (((u8 *) arg0) + 0xA8)) = arg1;
    }
    var_f1 = 1.0f;
    while (var_f12 > 0.0f) {
        var_f12 -= var_f1;
        var_f1 += 1.0f;
    }
    *((f32 *) (((u8 *) arg0) + 0x68)) = var_f1;
    if (btlActingUnit[0] < 0xC) {
        *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) | 8);
    }
    FxTraceStopAll(*((s32 *) (((u8 *) arg0) + 0)), var_f12);
    temp_a1 = *((s32 *) (((u8 *) arg0) + 0));
    *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) & 0xFFFFFFFE);
    *((f32 *) (((u8 *) arg0) + 0xC)) = 1.0f;
    if (temp_a1 < 4) {
        *((s32 *) ((temp_a1 * 4) + ((u8 *) (&btlUnitCryDelay)))) = 0;
    }
    if ((*((s32 *) (((u8 *) arg0) + 0x1C0))) & 4) {
        if ((*((s32 *) (((u8 *) arg0) + 0x48))) == 0x42) {
            if ((*((s32 *) (((u8 *) arg0) + 0x50))) > 0) {
                *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                return;
            }
            return;
        }
        goto block_17;
    }
    block_17:
    *((s32 *) (((u8 *) arg0) + 0x34)) = 0;
    *((f32 *) (((u8 *) arg0) + 0x3C)) = 0.5f;
    *((s32 *) (((u8 *) arg0) + 0x30)) = 0;
    if ((*((s32 *) (((u8 *) arg0) + 0x48))) >= 0x80) {
        *((s32 *) (((u8 *) arg0) + 0xDC)) = *((s32 *) (((u8 *) arg0) + 0x48));
        *((s32 *) (((u8 *) arg0) + 0xE0)) = (s32) (*((s32 *) (((u8 *) arg0) + 0x50)));
    }
    BtlUnitSetState(arg0, arg2);
}

typedef struct {
    s32 unk0;
    Actor *unit;
    s32 facing;             /* +0x8 */
    s32 unkC;
    s32 action;             /* +0x10 */
    u8 pad14[0xC];
    s32 flags;              /* +0x20 */
    u8 pad24[0x18];
    s32 unk3C;
} Reaction0011CB08;

typedef struct {
    s32 id;
    s32 unk4;
    u32 flags8;             /* +0x8 */
    u8 padC[0x64];
    f32 radius;             /* +0x70 */
    u8 pad74[0xC];
    f32 x, y, z;            /* +0x80 */
} Unit0011CB08;

extern f32 *UnitPartPosition(s32, s32);
extern void FxHitSpawn(s32, s32, f32 *, s32);
extern void SparkSpawn(s32, f32 *, s32);
extern void FxAfterimageSnapshot(Unit0011CB08 *, s32, f32, f32, f32);
extern void BtlFadeStart(s32, s32, s32, s32);
extern void DamageGaugeAdd(s32, f32 *);
extern void BtlHudDamageNumSpawn(s32, f32 *, s32);
extern s32 SePlay(s32, f32 *);

/* The sparks, mark and sound of one hit. */
void BtlHitShowEffect(Reaction0011CB08 *hit) {
    Unit0011CB08 *unit = (Unit0011CB08 *)hit->unit;
    f32 at[3];

    at[0] = unit->x + unit->radius * 0.5f * njSin(hit->facing);
    at[1] = UnitPartPosition(unit->id, 1)[1];
    at[2] = unit->z + unit->radius * 0.5f * njCos(hit->facing);
    if (hit->flags & 0x400) {
        FxHitSpawn(3, unit->id, at, hit->facing);
        SparkSpawn(8, at, hit->facing);
        if (hit->unkC >= 0) {
            BtlFadeStart(1, 0xC00080FF, 0x80FF, 0x10);
        }
    } else {
        if (hit->unkC >= 0) {
            DamageGaugeAdd(hit->unkC, (f32 *)unit);
        } else if (hit->unkC == -1) {
            DamageGaugeAdd(0, (f32 *)unit);
        }
        if (hit->action != 0x45) {
            FxHitSpawn(1, unit->id, at, hit->facing);
            if (!(unit->flags8 & 0x20)) {
                FxAfterimageSnapshot(unit, 0, 1.0f, 0.0f, 0.0f);
            }
        }
        if (hit->unk3C >= 0) {
            SparkSpawn(hit->unk3C + 2, at, hit->facing);
        } else {
            SparkSpawn(1, at, hit->facing);
        }
        if (hit->flags & 0x200) {
            SePlay(0x19, &unit->x);
            BtlFadeStart(1, 0xC0FF0000, 0xFF0000, 0x10);
        }
    }
    if (hit->unkC >= 0) {
        BtlHudDamageNumSpawn(hit->unkC, at, hit->flags);
        if (hit->unkC == 0) {
            SePlay(0x16, &unit->x);
            return;
        }
    }
    SePlay(0x17, &unit->x);
}
