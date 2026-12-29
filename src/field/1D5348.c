#include "common.h"

typedef struct {
    u16 unk0;
    s16 kind;
    u8 pad4[8];
    s32 unkC;
} Obj001D5348;

typedef struct {
    u8 pad0[3];
    u8 flags;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} Node001D5348;

extern struct {
    s32 count;
} *chrTenants;
extern Obj001D5348 *ChrTenantGetChecked(s32 index);
extern s32 FldPointLightFindById(s32 kind);
extern Node001D5348 *FldPointLightAdd(s32 kind);
extern void FldPointLightAttachPart(Node001D5348 *node, s32 arg1, s32 arg2);
extern void LightSetRangeTenant(Node001D5348 *node, f32 near, f32 far);
extern void LightSetPositionXYZTenant(Node001D5348 *node, f32 x, f32 y, f32 z);
extern void LightSetIntensityTenant(Node001D5348 *node, f32 x, f32 y);

void ChrTenantLightsSetup(void) {
    s32 n = chrTenants->count;
    s32 i;

    for (i = 0; i < n; i++) {
        Obj001D5348 *o = ChrTenantGetChecked(i);
        Node001D5348 *node;

        if (o == 0) {
            break;
        }
        if (o->kind < 0xF0) {
            continue;
        }
        if (FldPointLightFindById(o->kind) != 0) {
            continue;
        }
        node = FldPointLightAdd(o->kind);
        node->flags |= 1;
        FldPointLightAttachPart(node, o->unkC, 1);
        node->unk4 = 0;
        node->unk8 = 0;
        node->unkC = 0;
        LightSetRangeTenant(node, 100.0f, 500.0f);
        LightSetPositionXYZTenant(node, 0.0f, 0.0f, 0.0f);
        LightSetIntensityTenant(node, 1.0f, 0.0f);
    }
}
