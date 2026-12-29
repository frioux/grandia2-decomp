#include "common.h"

typedef struct Text {
    f32 pos[3];
    f32 scale[2];
    s32 unk14;
    void *unk18;
    void *unk1C;
} __attribute__((aligned(16))) Text;
typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;
typedef struct Chr {
    u8 pad0[2];
    s16 member;
    u8 pad4[0x20];
    Model *model;
} Chr;
typedef struct Member {
    u8 pad0[0x67];
    u8 status;
    u8 pad68[4];
} Member;
typedef struct Party {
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
