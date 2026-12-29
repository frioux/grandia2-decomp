/* The icons over characters' heads, and the direction helpers they use. */
#include "common.h"
#include "field_matrix.h"
#include "slots.h"
#include "nj_sprite.h"
#include "field_model.h"
#include "field_party.h"
#include "field_member.h"

#define COS(x) cosf(x)
#define SIN(x) sinf(x)

typedef NJS_SPRITE IconSprite __attribute__((aligned(16)));

/* matching quirk: the slot read as a word; through njDrawSprite3D's function
 * pointer the stores before the call are scheduled otherwise */
#define DrawIcon ((void (*)(IconSprite *, s32, s32))*(s32 *)njDrawSprite3DSlot)

extern u8 gChrTenantIconShown;
extern f32 gChrTenantIcon[];  /* x, y, z, frame */
extern Party gParty;
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXANIM gFieldStatusIconAnim[];
extern u8 gPartyStatusNew[];
extern u8 gPartyStatusSeen[];
extern SaveMember *gMembers;
s32 ScriptFlagTestBit(s32, s32, s32);
FieldActor *PartyMemberGet(s32);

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

/* The status icons over the heads of members whose status has just changed, and
 * the icon over a tenant when one is shown. */
void FieldHeadIconsDraw(void) {
    IconSprite t;
    s32 i;
    s32 k;
    if (gChrTenantIconShown != 0) {
        t.sx = 1.0f;
        t.sy = 1.0f;
        t.ang = 0;
        t.tlist = &gMsgTexList;
        t.tanim = gFieldStatusIconAnim;
        t.p.x = gChrTenantIcon[0] + 0.0f;
        t.p.y = gChrTenantIcon[1] + 250.0f;
        t.p.z = gChrTenantIcon[2] + 0.0f;
        DrawIcon(&t, (s32) (gChrTenantIcon[3] - 1.0f), 0x30);
    }
    for (i = 0; i < gParty.count; i++) {
        if (ScriptFlagTestBit(0x19, 0, 1) != 0) {
            FieldActor *c = PartyMemberGet(i);
            SaveMember *m = &gMembers[c->chrNo - 1];
            u8 *seen = &gPartyStatusSeen[i];
            if (m->status != (*seen)) {
                gPartyStatusNew[i] = m->status & (~(*seen));
                *seen = m->status;
            }
            if (gPartyStatusNew[i] != 0) {
                ChrModel *model = c->model;
                t.sx = 2.0f;
                t.sy = 2.0f;
                t.p.x = model->pos[0] + 0.0f;
                t.p.y = model->pos[1] + 200.0f;
                t.p.z = model->pos[2] + 0.0f;
                t.ang = 0;
                t.tlist = &gMsgTexList;
                t.tanim = gFieldStatusIconAnim;
                for (k = 0; k < 8; k++) {
                    if ((gPartyStatusNew[i] >> k) & 1) {
                        DrawIcon(&t, k, 0x30);
                    }
                }
            }
        } else {
            gPartyStatusNew[i] = 0;
        }
    }
}
