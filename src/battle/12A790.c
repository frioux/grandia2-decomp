#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern void BtlSortListAlloc(u32 **, s32);
extern void BtlDrawTriangle2D(u32 **, f32, s32, s32);
extern void BtlSortListFree(u32 **);

/* Draws a square for every unit on a map, the party in one colour. */
void DbgBtlDrawUnitMap(f32 x, f32 z, f32 scale) {
    f32 *xy;
    u32 *colour;
    struct {
        f32 *points;
        u32 *colours;
    } shape;
    Actor *unit;
    s32 i;

    BtlSortListAlloc((u32 **)&shape, 4);
    for (i = 0, unit = btlUnits; i < 12; i++, unit++) {
        if (unit->life >= 2) {
            if (i < 4) {
                shape.colours[0] = shape.colours[1] = shape.colours[2] = shape.colours[3] = 0xC000F000;
            } else {
                shape.colours[0] = shape.colours[1] = shape.colours[2] = shape.colours[3] = 0xC0F00000;
            }
            xy = shape.points;
            xy[0] = xy[6] = unit->position.x * scale + x;
            xy[1] = (unit->position.z + *(f32 *)((u8 *)unit + 0x70)) * scale + z;
            xy[7] = (unit->position.z - *(f32 *)((u8 *)unit + 0x70)) * scale + z;
            xy[2] = (unit->position.x + *(f32 *)((u8 *)unit + 0x70)) * scale + x;
            xy[4] = (unit->position.x - *(f32 *)((u8 *)unit + 0x70)) * scale + x;
            xy[3] = xy[5] = unit->position.z * scale + z;
            BtlDrawTriangle2D((u32 **)&shape, -2.8f, 2, 0x62);
        }
    }
    BtlSortListFree((u32 **)&shape);
}
