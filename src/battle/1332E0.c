#include "common.h"

extern s32 btlIpGaugeShown;

typedef struct {
    u8 unk0[0x58];
    s32 next;
    u8 unk5C[0x18];
    s32 unk74;
    u8 unk78[0x254 - 0x78];
} Actor;
typedef struct {
    s32 unk0;
    s32 index;
    s32 unk8;
} Current;
extern Actor btlUnits[];
extern Current btlIpGauge;
extern s32 BtlAreaTargetMask();

void IpGaugeSetShown(s32 arg0) {
    if (arg0 == 0) {
        btlIpGaugeShown = 0;
        return;
    }
    btlIpGaugeShown = 1;
}

void IpGaugeSetActor(s32 arg0) {
    *(f32 *)((u8 *)(&btlIpGauge) + 0) = 1.0f;
    *(s32 *)((u8 *)(&btlIpGauge) + 4) = arg0;
}

void IpGaugeSetTargets(void) {
    s32 n = btlUnits[btlIpGauge.index].next;

    if (n >= 4 && (&btlUnits[n])->unk74 <= 4) {
        btlIpGauge.unk8 = BtlAreaTargetMask(&btlUnits[n]);
    }
}
