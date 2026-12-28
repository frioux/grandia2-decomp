#include "common.h"

typedef struct {
    u16 unk0;
    s16 count;
} Motion001D7870;

typedef struct {
    u8 pad0[0x24];
    s32 value;
    u8 pad28[0xC];
    s32 angle;
    f32 pos[3];
    s8 area;
    s8 state;
    u8 pad46[0x5A];
    Motion001D7870 *motions[4];
} Act001D7870;

extern s32 ChrTenantFindAreaPoint(Act001D7870 *o, f32 *pos, s32 arg2);
extern void ChrTenantAreaGetPoint(Act001D7870 *o, s32 motion, f32 *pos);
extern s32 ChrTenantMoveToward(Act001D7870 *o, f32 *pos, s32 arg2, s32 arg3);

s32 ChrTenantOpWalkToPoint(void *arg0, Act001D7870 *o, s32 mode, s32 arg3) {
    f32 pos[3];
    f32 unused[3];
    s32 motion;

    if (o->state != 3) {
        o->state = 3;
        motion = mode;
        switch (motion) {
        case 7:
            if (o->motions[o->area]->count == 0) {
                motion = 1;
            } else {
                motion = (*(s32 (**)(void))0x101970)() % o->motions[o->area]->count + 1;
            }
            break;
        case 8:
            motion = ChrTenantFindAreaPoint(o, pos, 0);
            break;
        case 9:
            motion = ChrTenantFindAreaPoint(o, pos, 1);
            break;
        }
        ChrTenantAreaGetPoint(o, motion, o->pos);
    }
    o->angle = o->value * 360.0 / 65536.0;
    return ChrTenantMoveToward(o, o->pos, arg3, 1);
}
