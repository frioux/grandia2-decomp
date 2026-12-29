#include "common.h"
#include "slots.h"

typedef struct {
    f32 fade;
    s32 unk4;
    s32 unk8;
    s32 opening;
    s32 count;
    f32 width;
} Unk165DD0;

extern Unk165DD0 btlIpGauge;

void IpGaugeUpdate(void) {
    s32 n;
    Unk165DD0 *s;

    btlIpGauge.fade -= 0.025f;
    if (btlIpGauge.fade < 0.0f) {
        btlIpGauge.fade = 0.0f;
    }
    s = &btlIpGauge;
    if (s->opening == 0) {
        n = s->count;
        if (n <= 0) {
            return;
        }
        n--;
        s->count = n;
        if (n <= 0) {
            s->width = 128.0f;
            return;
        }
    } else {
        n = s->count;
        if (n >= 0x10) {
            return;
        }
        n++;
        s->count = n;
        if (n >= 0x10) {
            s->width = 0.0f;
            return;
        }
    }
    s->width = (1.0f - njSin(n << 10)) * 128.0f;
}
