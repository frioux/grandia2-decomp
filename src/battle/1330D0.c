#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    s32 unk0;
    u8 pad4[0xC];
} Unk16F670Slot;
typedef struct {
    s32 id;
    s32 value;
    s32 unk8;
    s32 unkC;
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[4];
    f32 unk20[5];
    Unk16F670Slot slots[8];
} Unk16F670;
typedef struct {
    f32 fade;
    s32 index;
    s32 unk8;
    s32 opening;
    s32 count;
    f32 width;
} Unk165DD0;
typedef struct {
    s32 state;
    f32 scroll;
    f32 level;
} Unk16F940;
extern Unk16F670 btlIpPanels[];
extern s32 btlIpPanelShake[];
extern Unk165DD0 btlIpGauge;
extern Unk16F940 btlRageGaugeView;
extern s32 btlHudHideFlags;
extern void BtlHudDmgInit(void);

/* Resets the gauges and panels of the battle display. */
void IpInit(void) {
    s32 i;
    Unk16F670 *e;
    btlHudHideFlags = 0x100E;
    BtlHudDmgInit();
    e = btlIpPanels;
    for (i = 0; i < 4; i++) {
        e->id = 1;
        e->value = 1;
        e->x = (i * 160.0f) + 8.0f;
        e->y = -80.0f;
        e->unk20[0] = (e->unk20[1] = 0.0f);
        e->unk20[4] = 0.0f;
        e->unk20[3] = 0.0f;
        e->unk20[2] = 0.0f;
        e->slots[7].unk0 = 0;
        e->slots[6].unk0 = 0;
        e->slots[5].unk0 = 0;
        e->slots[4].unk0 = 0;
        e->slots[3].unk0 = 0;
        e->slots[2].unk0 = 0;
        e->slots[1].unk0 = 0;
        e->slots[0].unk0 = 0;
        e->unkC = 0;
        btlIpPanelShake[i] = 0;
        e++;
    }
    btlIpGauge.width = 128.0f;
    btlIpGauge.index = 4;
    btlIpGauge.opening = 0;
    btlIpGauge.fade = 0.0f;
    btlRageGaugeView.scroll = 0;
    btlRageGaugeView.state = 0;
    btlIpGauge.count = 0;
    btlIpGauge.unk8 = 0;
}
