#include "common.h"

typedef struct {
    f32 fade;
    s32 unk4;
    s32 unk8;
    s32 opening;
    s32 count;
    f32 width;
} Unk165DD0;

extern Unk165DD0 D_00165DD0;

void func_001333A0(void) {
    s32 n;
    Unk165DD0 *s;

    D_00165DD0.fade -= 0.025f;
    if (D_00165DD0.fade < 0.0f) {
        D_00165DD0.fade = 0.0f;
    }
    s = &D_00165DD0;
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
    s->width = (1.0f - (*(f32 (**)(s32))0x100A44)(n << 10)) * 128.0f;
}
