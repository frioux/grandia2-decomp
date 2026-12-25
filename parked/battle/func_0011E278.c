/* Parked: score 20. Applies damage or healing to a unit; one register differs. */
#include "common.h"
#include "battle.h"

typedef struct {
    u8 pad0[0xC];
    s32 max_hp;
    s32 hp;
    u8 pad14[0x88];
    s32 status;
} Stats11E278;

typedef struct {
    u8 pad0[0x124];
    Stats11E278 stats;
} Unit11E278;

extern s32 D_00165640;
extern Vec3f *UnitPartPosition(s32, s32);
extern void func_001205C0(s32, Vec3f *, s32);
extern void func_001206A8(BattleUnit *, s32, f32, f32, f32);
extern void func_0012E4A0(BattleUnit *);
extern void func_00138060(s32, Vec3f *, s32);
extern void SePlay(s32, f32 *);
extern void func_0011C9A8(BattleUnit *, s32, s32, f32);
extern void func_0011BD68(BattleUnit *, s32, s32, s32);

/* Takes a unit's hit points away, or gives them back for a negative amount. */
void func_0011E278(BattleUnit *unit, s32 damage, s32 flags) {
    Stats11E278 *stats = &((Unit11E278 *)unit)->stats;
    Vec3f pos;

    if (D_00165640 != 0x80 && damage >= 0) {
        return;
    }
    if (stats->hp <= 0) {
        return;
    }
    pos = *UnitPartPosition(unit->id, 1);
    if (damage >= 0) {
        if (!(flags & 2)) {
            func_001205C0(1, &pos, unit->facing);
            if (!(*(s32 *)&unit->pad8[0] & 0x20)) {
                func_001206A8(unit, 0, 1.0f, 0.0f, 0.0f);
            }
        }
        if (flags & 4) {
            func_0012E4A0(unit);
        }
        if (flags & 1) {
            func_00138060(damage, &pos, 5);
        }
        SePlay(0x17, unit->position);
        if (!(stats->status & 6)) {
            func_0011C9A8(unit, unit->facing, 0x41, 0.0f);
        }
    } else {
        stats->hp -= damage;
        if (stats->hp < 0) {
            stats->hp = 0;
        } else if (stats->hp > stats->max_hp) {
            stats->hp = stats->max_hp;
        }
        if (flags & 1) {
            func_00138060(-damage, &pos, 1);
        }
        SePlay(0xA, unit->position);
        return;
    }
    func_0011BD68(unit, damage, 0, 0);
}
