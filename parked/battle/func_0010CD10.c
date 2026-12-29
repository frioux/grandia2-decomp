#include "common.h"
#include "slots.h"

/* Parked: score 865. The registers of the two result globals and of the side selection. */

typedef struct {
    f32 x, y, z;
} Vec0010CD10;

typedef struct {
    Vec0010CD10 from;
    Vec0010CD10 dir;
} Line0010CD10;

typedef struct {
    u8 pad0[0x24];
    s16 range;                  /* +0x24 */
    u8 pad26[0x16];
} Skill0010CD10;

typedef struct {
    u8 pad0[0x16];
    s8 target;                  /* +0x16 */
    s8 area;                    /* +0x17 */
    u8 pad18[4];
    s16 range;                  /* +0x1C */
    u8 pad1E[0x12];
    u8 flags;                   /* +0x30 */
    u8 pad31[0x3B];
} Move0010CD10;

typedef struct {
    s8 target;                  /* +0x0 */
    s8 area;                    /* +0x1 */
    u8 pad2[2];
    s16 range;                  /* +0x4 */
    u8 pad6[0x10];
    s8 flags;                   /* +0x16 */
} Effect0010CD10;

typedef struct {
    u8 pad0[0x48];
    s32 data;                   /* +0x48 */
    u8 pad4C[4];
} Item0010CD10;

typedef struct {
    s32 id;                     /* +0x0 */
    u8 pad4[0x44];
    s32 state;                  /* +0x48 */
    u8 pad4C[0xC];
    s32 target;                 /* +0x58 */
    u8 pad5C[0x18];
    s32 skill;                  /* +0x74 */
    s32 move;                   /* +0x78 */
    u8 pad7C[4];
    Vec0010CD10 pos;            /* +0x80 */
    u8 pad8C[0x94];
    u8 *stats;                  /* +0x120 */
    u8 pad124[0x130];
} Unit0010CD10;

extern Unit0010CD10 D_00161B18_[] asm("btlUnits");
extern Item0010CD10 *gItems;
extern Move0010CD10 *gPartyMoves;
extern s32 btlUnitMask;
extern s32 D_00164ECC;

#define NORMALIZE (*(void (**)(Vec0010CD10 *)) njUnitVectorSlot)
#define LINE_DISTANCE (*(f32 (**)(Vec0010CD10 *, Line0010CD10 *, s32)) njDistanceP2LSlot)
#define DOT (*(f32 (**)(Vec0010CD10 *, Vec0010CD10 *)) njInnerProductSlot)

s32 BtlAreaTargetMask(Unit0010CD10 *unit) {
    f32 range;
    s32 area;
    s32 min = 0x40;
    s32 mask;
    Unit0010CD10 *target;
    Unit0010CD10 *other;
    s32 i;

    if (unit->id < 4) {
        switch (unit->state) {
        case 0xA0:
        case 0xA1:
        case 0xA2: {
            Move0010CD10 *move = &gPartyMoves[unit->move];

            range = move->range;
            area = move->area;
            if (move->flags & 0x80) {
                if (move->target < 5 || move->target == 8) {
                    min = 2;
                }
            }
            break;
        }
        case 0xA3: {
            Effect0010CD10 *effect = (Effect0010CD10 *) ((u8 *) gItems + gItems[unit->move].data);

            range = effect->range;
            area = effect->area;
            if (effect->flags & 0x80) {
                if (effect->target < 5 || effect->target == 8) {
                    min = 2;
                }
            }
            break;
        }
        }
    } else {
        Skill0010CD10 *skill = (Skill0010CD10 *) (unit->stats + (unit->skill * 0x3C + 0xDC));

        range = skill->range;
        area = *(s8 *) ((u8 *) skill + 0x1E);
    }
    mask = 0;
    target = &D_00161B18_[unit->target];
    switch (area) {
    case 1:
    case 4:
    case 8:
        mask = 1 << target->id;
        break;
    case 2:
    case 5:
        i = 7;
        other = D_00161B18_;
        if (target->id >= 4) {
            other = &D_00161B18_[4];
        }
        if (target->id <= 3) {
            i = 3;
        }
        for (; i >= 0; i--, other++) {
            if (other->state >= min &&
                njSqrt((other->pos.x - target->pos.x) * (other->pos.x - target->pos.x) +
                     (other->pos.z - target->pos.z) * (other->pos.z - target->pos.z)) <= range) {
                mask |= 1 << other->id;
            }
        }
        break;
    case 3:
    case 6:
        i = 7;
        other = D_00161B18_;
        if (target->id >= 4) {
            other = &D_00161B18_[4];
        }
        if (target->id <= 3) {
            i = 3;
        }
        for (; i >= 0; i--, other++) {
            if (other->state >= min) {
                mask |= 1 << other->id;
            }
        }
        break;
    case 7: {
        Line0010CD10 line;
        Vec0010CD10 dir;
        Vec0010CD10 pos;
        Vec0010CD10 rel;
        Vec0010CD10 ahead;

        line.from.x = unit->pos.x;
        line.from.y = 0.0f;
        line.from.z = unit->pos.z;
        dir.x = target->pos.x - unit->pos.x;
        dir.y = 0.0f;
        dir.z = target->pos.z - unit->pos.z;
        NORMALIZE(&dir);
        line.dir.x = dir.x;
        line.dir.y = dir.y;
        line.dir.z = dir.z;
        i = 7;
        other = D_00161B18_;
        if (target->id >= 4) {
            other = &D_00161B18_[4];
        }
        if (target->id <= 3) {
            i = 3;
        }
        for (; i >= 0; i--, other++) {
            if (other->state >= min) {
                pos.x = other->pos.x;
                pos.y = 0.0f;
                pos.z = other->pos.z;
                if (LINE_DISTANCE(&pos, &line, 0) <= range) {
                    rel.x = other->pos.x - unit->pos.x;
                    rel.y = 0.0f;
                    rel.z = other->pos.z - unit->pos.z;
                    ahead.x = line.dir.x;
                    ahead.y = line.dir.y;
                    ahead.z = line.dir.z;
                    if (DOT(&rel, &ahead) > 0.0f) {
                        mask |= 1 << other->id;
                    }
                }
            }
        }
        break;
    }
    case 9:
    case 10:
    case 11:
    case 12:
        if (area == 10) {
            other = D_00161B18_;
            i = 3;
            if (unit->id < 4) {
                other = &D_00161B18_[4];
            }
            if (unit->id <= 3) {
                i = 7;
            }
        } else if (area == 12) {
            other = D_00161B18_;
            i = 7;
            if (unit->id >= 4) {
                other = &D_00161B18_[4];
            }
            if (unit->id <= 3) {
                i = 3;
            }
        } else {
            other = D_00161B18_;
            i = 7;
            if (target->id <= 3) {
                i = 3;
            }
            if (target->id >= 4) {
                other = &D_00161B18_[4];
            }
        }
        for (; i >= 0; i--, other++) {
            if (other->state >= min &&
                njSqrt((other->pos.x - target->pos.x) * (other->pos.x - target->pos.x) +
                     (other->pos.z - target->pos.z) * (other->pos.z - target->pos.z)) <= range) {
                mask |= 1 << other->id;
            }
        }
        break;
    case 13:
        for (i = 0, other = D_00161B18_; i < 12; i++, other++) {
            if (other->state >= min &&
                njSqrt((other->pos.x - target->pos.x) * (other->pos.x - target->pos.x) +
                     (other->pos.z - target->pos.z) * (other->pos.z - target->pos.z)) <= range) {
                mask |= 1 << other->id;
            }
        }
        break;
    case 15:
        for (i = 0, other = D_00161B18_; i < 12; i++, other++) {
            if (other->state >= min) {
                mask |= 1 << other->id;
            }
        }
        break;
    }
    D_00164ECC = area;
    btlUnitMask = mask;
    return mask;
}
