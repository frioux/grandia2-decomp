#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x48];
    s32 kind;
    u8 unk4C[0x208];
} Unk161B18;

extern Unk161B18 btlUnits[];
extern s32 btlActingUnit;
extern u8 btlHudEnemyComboPopups[];
extern u8 btlHudPartyComboPopups[];
extern u8 D_00161AC0[];
extern void *D_00161AD4;
extern void func_001388E0(void);
extern void func_00138CA8(void);
extern void func_00137A90(void);
extern void DamageGaugesDraw(void);
extern void func_001366B8(void *list);
extern void func_00138558(void);
extern void func_00138258(void);

void BtlHudDmgDraw(void) {
    s32 i;

    njTextureFilterMode(1);
    njSetTexture(D_00161AC0);
    njQuadTextureStart(1);
    (*(s32 (**)(s32, u32))njSetQuadTextureSlot)(0, ~0u);
    func_001388E0();
    func_00138CA8();
    func_00137A90();
    i = btlActingUnit;
    if (i == 12 || btlUnits[i].kind != 0x81) {
        DamageGaugesDraw();
    }
    func_001366B8(btlHudEnemyComboPopups);
    func_001366B8(btlHudPartyComboPopups);
    func_00138558();
    njSetTexture(D_00161AD4);
    func_00138258();
    (*(s32 (**)(void))njQuadTextureEndSlot)();
    (*(void (**)(s32))njTextureFilterModeSlot)(0);
}
