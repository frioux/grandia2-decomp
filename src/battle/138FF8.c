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
extern void func_00137500(void);
extern void BtlHudGaugeUpdate(void);
extern void func_00136590(void *list);
extern void func_00138128(void);
extern void func_00138428(void);
extern void func_00138830(void);
extern void func_00138B98(void);

void BtlHudDmgUpdate(void) {
    s32 i;

    func_00137500();
    i = btlActingUnit;
    if (i == 12 || btlUnits[i].kind != 0x81) {
        BtlHudGaugeUpdate();
    }
    func_00136590(btlHudEnemyComboPopups);
    func_00136590(btlHudPartyComboPopups);
    func_00138128();
    func_00138428();
    func_00138830();
    func_00138B98();
}
