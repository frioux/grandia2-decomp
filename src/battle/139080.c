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
extern u8 btlFxTexList[];
extern void *btlMenuTextures;
extern void BtlHudLabelMarksDraw(void);
extern void BtlHudMissMarkersDraw(void);
extern void BtlHudDamageNumsDraw(void);
extern void DamageGaugesDraw(void);
extern void BtlHudComboPopupsDraw(void *list);
extern void BtlHudStatChangesDraw(void);
extern void BtlHudStatusIconsDraw(void);

void BtlHudDmgDraw(void) {
    s32 i;

    njTextureFilterMode(1);
    njSetTexture(btlFxTexList);
    njQuadTextureStart(1);
    (*(s32 (**)(s32, u32))njSetQuadTextureSlot)(0, ~0u);
    BtlHudLabelMarksDraw();
    BtlHudMissMarkersDraw();
    BtlHudDamageNumsDraw();
    i = btlActingUnit;
    if (i == 12 || btlUnits[i].kind != 0x81) {
        DamageGaugesDraw();
    }
    BtlHudComboPopupsDraw(btlHudEnemyComboPopups);
    BtlHudComboPopupsDraw(btlHudPartyComboPopups);
    BtlHudStatChangesDraw();
    njSetTexture(btlMenuTextures);
    BtlHudStatusIconsDraw();
    (*(s32 (**)(void))njQuadTextureEndSlot)();
    (*(void (**)(s32))njTextureFilterModeSlot)(0);
}
