/* Runs and draws the HUD parts above (hud_combo.c to hud_marks.c). */
#include "common.h"
#include "btl_hud.h"
#include "btl_actor.h"
#include "slots.h"

extern Actor btlUnits[];
extern s32 btlActingUnit;
extern void BtlHudDamageNumsUpdate(void);
extern void BtlHudGaugeUpdate(void);
extern void BtlHudComboPopupsUpdate(HudCombo *list);
extern void BtlHudStatusIconsUpdate(void);
extern void BtlHudStatChangesUpdate(void);
extern void BtlHudLabelMarksUpdate(void);
extern void BtlHudMissMarkersUpdate(void);
extern u8 btlFxTexList[];
extern void *btlMenuTextures;
extern void BtlHudLabelMarksDraw(void);
extern void BtlHudMissMarkersDraw(void);
extern void BtlHudDamageNumsDraw(void);
extern void DamageGaugesDraw(void);
extern void BtlHudComboPopupsDraw(HudCombo *list);
extern void BtlHudStatChangesDraw(void);
extern void BtlHudStatusIconsDraw(void);

void BtlHudReleaseHeld(void) {
    HudNumber *e = btlHudDamageNums;
    s32 i;

    for (i = 31; i >= 0; i--, e++) {
        if (e->kind != 0 && e->time < 0) {
            e->time = 0;
        }
    }
    for (i = 0; i < 12; i++) {
        if (btlHudStatusIcons[i] != 0 && btlHudStatusIcons[i]->time < 0) {
            btlHudStatusIcons[i]->time = 0;
        }
        if (btlHudStatChanges[i] != 0 && btlHudStatChanges[i]->time < 0) {
            btlHudStatChanges[i]->time = 0;
        }
    }
}

void BtlHudDmgUpdate(void) {
    s32 i;

    BtlHudDamageNumsUpdate();
    i = btlActingUnit;
    if (i == 12 || btlUnits[i].life != 0x81) {
        BtlHudGaugeUpdate();
    }
    BtlHudComboPopupsUpdate(btlHudEnemyComboPopups);
    BtlHudComboPopupsUpdate(btlHudPartyComboPopups);
    BtlHudStatusIconsUpdate();
    BtlHudStatChangesUpdate();
    BtlHudLabelMarksUpdate();
    BtlHudMissMarkersUpdate();
}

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
    if (i == 12 || btlUnits[i].life != 0x81) {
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
