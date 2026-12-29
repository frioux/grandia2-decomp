#include "common.h"

extern void BattleFree(void *);
extern s32 fxTraceStrips;

void FxTraceStripFree(s32 arg0) {
    void **temp_s0;
    void *temp_v0;
    if (arg0 >= 0) {
        temp_s0 = (s32 *) ((arg0 * 4) + ((u8 *) (&fxTraceStrips)));
        temp_v0 = *temp_s0;
        if (temp_v0 != 0) {
            BattleFree(*((void **) (((u8 *) temp_v0) + 0x1C)));
            BattleFree(*temp_s0);
            *temp_s0 = 0;
        }
    }
}

typedef struct {
    f32 x, y, z;
} Vec0012F400;

typedef struct {
    s32 x, y, z;
    s32 flags;
} Point0012F400;

typedef struct {
    s32 type;
    Vec0012F400 position;       /* +0x4 */
    s32 facing;                 /* +0x10 */
    Vec0012F400 angle;          /* +0x14 */
    f32 size;                   /* +0x20 */
    s32 handle[2];              /* +0x24 */
    s32 unk2C[4];               /* +0x2C */
    Point0012F400 point[4];     /* +0x3C */
} Trail0012F400;

typedef struct {
    s32 id;
    u8 pad4[0x34];
    f32 size;                   /* +0x38 */
    u8 pad3C[0x44];
    Vec0012F400 position;       /* +0x80 */
    u8 pad8C[0x1C];
    s32 facing;                 /* +0xA8 */
    u8 padAC[8];
    Vec0012F400 angle;          /* +0xB4 */
} Unit0012F400;

extern Trail0012F400 *fxUnitTraces[];
extern void *BattleAlloc(s32);
extern s32 FxTraceStripAlloc(s32);

/* Gives a unit's blade one more pair of points for its trail. */
void FxTraceStart(Unit0012F400 *unit, s32 blade, Point0012F400 *points, s32 length, s32 type) {
    Trail0012F400 *trail = fxUnitTraces[unit->id];
    s32 i;
    s32 j;

    if (trail == NULL) {
        trail = fxUnitTraces[unit->id] = BattleAlloc(0x7C);
        trail->handle[1] = -1;
        trail->handle[0] = -1;
        trail->unk2C[3] = 0xFF;
        trail->unk2C[2] = 0xFF;
        trail->unk2C[1] = 0xFF;
        trail->unk2C[0] = 0xFF;
        trail->type = type;
        trail->position = unit->position;
        trail->facing = unit->facing;
        trail->angle = unit->angle;
        trail->size = unit->size;
    }
    if (trail->handle[blade] < 0) {
        trail->handle[blade] = FxTraceStripAlloc(length * type);
    }
    blade *= 2;
    for (i = 0; i < 2; i++) {
        if (points->flags > 0xFFFF || type >= 2) {
            points->flags &= 0xFFFF;
            trail->unk2C[blade + i] = 0;
        } else {
            trail->unk2C[blade + i] = 1;
        }
        trail->point[blade + i] = *points;
        points++;
    }
}
