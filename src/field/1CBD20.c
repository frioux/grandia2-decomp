#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[3];
    u8 flags;
} Node1CBD20;

typedef struct {
    u8 pad0[0x38];
    s16 unk38;
    u8 pad3A[6];
    s32 unk40;
    u8 pad44[0x20];
    s32 handle;
} Model1CBD20;

typedef struct {
    u8 pad0[4];
    u8 unk4;
    u8 unk5;
    u16 unk6;
    u16 flags;
    u8 unkA;
    u8 padB[3];
    u16 unkE;
    u8 pad10[0x14];
    Model1CBD20 *model;
} Obj1CBD20;

extern u8 *PartyGetState(void);
extern u8 *gPartyStatePtr;
extern Obj1CBD20 *PartyGetMemberById(s32 id);
extern Obj1CBD20 *PartyMemberGet(s32 index);
extern s32 FldPointLightFindById(s32 kind);
extern Node1CBD20 *FldPointLightAdd(s32 kind);
extern void FldPointLightAttachPart(Node1CBD20 *node, Model1CBD20 *model, s32 arg2);
extern void LightSetRangeParty(Node1CBD20 *node, f32 x, f32 y);
extern void LightSetPositionXYZParty(Node1CBD20 *node, f32 x, f32 y, f32 z);
extern void LightSetIntensityParty(Node1CBD20 *node, f32 x, f32 y);
extern s32 ScriptFlagTestBit(s32 index, s32 bit, s32 value);

/* set the walkers back for a new area */
void PartyModelsSetup(void) {
    Obj1CBD20 *o;
    Model1CBD20 *m;
    s32 i;
    s32 found;
    Node1CBD20 *node;

    gPartyStatePtr = PartyGetState();
    gPartyStatePtr[1] = 0;
    for (i = 1; i < 10; i++) {
        o = PartyGetMemberById(i);
        if (o != 0) {
            m = o->model;
            o->unk4 = 0;
            o->unk5 = 0;
            o->unkA = 0;
            o->unk6 = 0;
            o->flags = 0x48F;
            do {
                o->unkE = 0;
            } while (0);
            m->unk40 = 0;
            m->unk38 = 1;
        }
    }
    o = PartyMemberGet(0);
    o->flags |= 0x800;
    o = PartyGetMemberById(8);
    m = o->model;
    m->unk38 = 1;
    m->unk40 = 0;
    if (m->handle != 0) {
        (*(void (**)(s32))njReleaseTextureSlot)(m->handle);
        m->handle = 0;
    }
    found = FldPointLightFindById(0xFF);
    node = (Node1CBD20 *)found;
    if (found == 0) {
        node = FldPointLightAdd(0xFF);
        FldPointLightAttachPart(node, m, 1);
        LightSetRangeParty(node, 100.0f, 500.0f);
        LightSetPositionXYZParty(node, 0.0f, 0.0f, 0.0f);
        LightSetIntensityParty(node, 1.0f, 0.0f);
    }
    if (ScriptFlagTestBit(0x19, 2, 1) != 0) {
        o->flags |= 1;
        node->flags |= 1;
    } else {
        o->flags &= 0xFFFE;
    }
    o = PartyGetMemberById(9);
    m = o->model;
    o->flags &= 0xFBFA;
    m->unk38 = 1;
    m->unk40 = 0;
}
