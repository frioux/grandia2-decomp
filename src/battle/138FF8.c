#include "common.h"

typedef struct {
    u8 unk0[0x48];
    s32 kind;
    u8 unk4C[0x208];
} Unk161B18;

extern Unk161B18 btlUnits[];
extern s32 btlActingUnit;
extern u8 btlHudEnemyComboPopups[];
extern u8 btlHudPartyComboPopups[];
extern void BtlHudDamageNumsUpdate(void);
extern void BtlHudGaugeUpdate(void);
extern void BtlHudComboPopupsUpdate(void *list);
extern void BtlHudStatusIconsUpdate(void);
extern void BtlHudStatChangesUpdate(void);
extern void BtlHudLabelMarksUpdate(void);
extern void BtlHudMissMarkersUpdate(void);

void BtlHudDmgUpdate(void) {
    s32 i;

    BtlHudDamageNumsUpdate();
    i = btlActingUnit;
    if (i == 12 || btlUnits[i].kind != 0x81) {
        BtlHudGaugeUpdate();
    }
    BtlHudComboPopupsUpdate(btlHudEnemyComboPopups);
    BtlHudComboPopupsUpdate(btlHudPartyComboPopups);
    BtlHudStatusIconsUpdate();
    BtlHudStatChangesUpdate();
    BtlHudLabelMarksUpdate();
    BtlHudMissMarkersUpdate();
}
