/* The icons over characters' heads, and the direction helpers they use. */
#include "common.h"
#include "field_matrix.h"
#include "slots.h"

#define COS(x) cosf(x)
#define SIN(x) sinf(x)

typedef struct {
    f32 pos[3];
    f32 scale[2];
    s32 unk14;
    void *unk18;
    void *unk1C;
} __attribute__((aligned(16))) Text;

typedef struct {
    u8 unk0[0x8];
    f32 pos[3];
} Model;

typedef struct {
    u8 unk0[0x2];
    s16 member;
    u8 unk4[0x20];
    Model *model;
} Chr;

typedef struct {
    u8 unk0[0x67];
    u8 status;
    u8 unk68[0x4];
} Member;

typedef struct {
    s16 unk0;
    s16 count;
} Party;

extern u8 gChrTenantIconShown;
extern f32 gChrTenantIcon[];
extern Party gParty;
extern u8 gMsgTexList[];
extern u8 gFieldStatusIconAnim[];
extern u8 gPartyStatusNew[];
extern u8 gPartyStatusSeen[];
extern Member *gMembers;
s32 ScriptFlagTestBit(s32, s32, s32);
Chr *PartyMemberGet(s32);

/* The heading, in the game's angle units, of a direction on the ground. */
void FldDirToRot(f32 *v, s32 *out) {
    f32 x = v[0];
    f32 z = v[2];
    f32 s = InvSqrt(x * x + z * z);

    x *= s;
    z *= s;
    if (x > 0.0f) {
        out[1] = (s32)((double)acosf(z) * 65536.0 / 6.283184);
    } else {
        out[1] = (s32)((double)acosf(-z) * 65536.0 / 6.283184) + 0x8000;
    }
}

/* The place at distance r and the given two angles, in degrees. */
void FieldPolarOffset(f32 *out, f32 r, f32 pitch, f32 turn) {
    double a, cp, ct, sp, st, limit;

    a = pitch;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    cp = 0.0;
    limit = 90.0;
    if (a != limit) {
        cp = COS((f32)((double)pitch * 3.141592 / 180.0));
    }
    a = turn;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    ct = a != limit ? COS((f32)((double)turn * 3.141592 / 180.0)) : 0.0;
    a = pitch;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    limit = 180.0;
    sp = a != limit ? SIN((f32)((double)pitch * 3.141592 / 180.0)) : 0.0;
    a = turn;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    limit = 180.0;
    st = a != limit ? SIN((f32)((double)turn * 3.141592 / 180.0)) : 0.0;
    out[0] = (double)r * sp * st;
    out[1] = 0.0f;
    out[2] = (double)r * sp * ct * -1.0;
}

void FieldHeadIconsDraw(void) {
    Text t;
    s32 i;
    s32 k;
    if (gChrTenantIconShown != 0) {
        t.scale[0] = 1.0f;
        t.scale[1] = 1.0f;
        t.unk14 = 0;
        t.unk18 = gMsgTexList;
        t.unk1C = gFieldStatusIconAnim;
        t.pos[0] = gChrTenantIcon[0] + 0.0f;
        t.pos[1] = gChrTenantIcon[1] + 250.0f;
        t.pos[2] = gChrTenantIcon[2] + 0.0f;
        ((void (*)(Text *, s32, s32)) (*((s32 *) 0x100618)))(&t, (s32) (gChrTenantIcon[3] - 1.0f), 0x30);
    }
    for (i = 0; i < gParty.count; i++) {
        if (ScriptFlagTestBit(0x19, 0, 1) != 0) {
            Chr *c = PartyMemberGet(i);
            Member *m = &gMembers[c->member - 1];
            u8 *seen = &gPartyStatusSeen[i];
            if (m->status != (*seen)) {
                gPartyStatusNew[i] = m->status & (~(*seen));
                *seen = m->status;
            }
            if (gPartyStatusNew[i] != 0) {
                Model *model = c->model;
                t.scale[0] = 2.0f;
                t.scale[1] = 2.0f;
                t.pos[0] = model->pos[0] + 0.0f;
                t.pos[1] = model->pos[1] + 200.0f;
                t.pos[2] = model->pos[2] + 0.0f;
                t.unk14 = 0;
                t.unk18 = gMsgTexList;
                t.unk1C = gFieldStatusIconAnim;
                for (k = 0; k < 8; k++) {
                    if ((gPartyStatusNew[i] >> k) & 1) {
                        ((void (*)(Text *, s32, s32)) (*((s32 *) 0x100618)))(&t, k, 0x30);
                    }
                }
            }
        } else {
            gPartyStatusNew[i] = 0;
        }
    }
}
