#include "common.h"
#include "slots.h"

extern s32 gFieldMonsterContactOn;

void FieldMonsterContactSet(s32 value) {
    gFieldMonsterContactOn = value;
}

s32 FieldMonsterContactGet(void) {
    return gFieldMonsterContactOn;
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    u8 pad0[8];
    f32 position[3];
    u8 pad14[0x10];
    struct Body *body;
    u8 pad28[0x30];
    f32 heading;
    u8 pad5C[4];
    f32 radius;
} Model;

typedef struct Body {
    u8 pad0[8];
    f32 position[3];
    u8 pad14[0x4C];
    f32 radius;
} Body;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x1A];
    Body *body;
} Member;

extern f32 fabsf(f32 x);
extern Member *PartyMemberGet(s32);
extern s32 PartyGetCount(void);
extern void VecSubDirMoveCmd(Vec4 *, f32 *, f32 *);

/* Which party members touch `model`: bit 0 when any does, bit 4 + i for
 * member i. */
s32 FieldModelTouchesParty(Model *model) {
    s32 mask = 0;
    s32 i;
    s32 count;

    count = PartyGetCount();

    for (i = 0; i < count; i++) {
        Member *member = PartyMemberGet(i);

        if (member == 0) {
            break;
        }
        if (!(member->flags & 0x1000)) {
            f32 *from = model->position;
            f32 *to = member->body->position;
            f32 reach = model->radius;
            f32 radius = member->body->radius;
            Vec4 delta;
            f32 distance;
            f32 height;
            f32 dx;

            reach *= 0.5f;
            if (reach > 100.0f) {
                reach = 100.0f;
            }
            if (reach < 40.0f) {
                reach = 40.0f;
            }
            VecSubDirMoveCmd(&delta, from, to);
            dx = delta.x;
            height = delta.y;
            delta.w = 0;
            distance = sqrtf(dx * dx + delta.z * delta.z);
            if (!(radius + reach < fabsf(height + model->heading - 90.0f)) && distance < radius + 40.0f) {
                mask |= 1 | (1 << (i + 4));
            }
        }
    }
    return mask;
}
