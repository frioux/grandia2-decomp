#include "common.h"
#include "field_occ.h"

typedef struct Haze {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    s32 color;
} Haze;
void FadeGet(s32 *, f32 *);
void FogGetColor(s32 *);
void FogGetRange(f32 *, f32 *, f32 *, f32 *);
Haze *ScreenFadeGetRecord(s32);

void OccFogFadeForwardStart(OccEntry *o) {
    OccFogFade *s = &o->params.fogFade;
    f32 range[4];
    f32 z[4];
    s32 c;
    Haze *h;

    switch (s->mode) {
    case 0:
        FadeGet(&c, range);
        range[1] = 0;
        z[0] = 0;
        z[1] = 0;
        break;
    case 1:
        FogGetColor(&c);
        FogGetRange(z, range, &z[1], &range[1]);
        break;
    case 2:
        h = ScreenFadeGetRecord(1);
        h->unk0 = 1;
        range[0] = h->unk4;
        range[1] = 0;
        z[0] = 0;
        z[1] = 0;
        h->unk8 = s->haze;
        c = h->color;
        break;
    }
    o->timer = s->time;
    s->count = 0;
    s->colorFrom[0] = (c >> 16) & 0xFF;
    s->colorFrom[1] = (c >> 8) & 0xFF;
    s->colorFrom[2] = c & 0xFF;
    s->rangeFrom[0] = range[0];
    s->rangeFrom[1] = range[1];
    s->zFrom[0] = z[0];
    s->zFrom[1] = z[1];
    s->colorStep[0] = (f32)s->to[0] - (f32)s->colorFrom[0];
    s->colorStep[1] = (f32)s->to[1] - (f32)s->colorFrom[1];
    s->colorStep[2] = (f32)s->to[2] - (f32)s->colorFrom[2];
    s->rangeStep[0] = s->range[0] - range[0];
    s->rangeStep[1] = s->range[1] - range[1];
    s->zStep[0] = s->z[0] - z[0];
    s->zStep[1] = s->z[1] - z[1];
}
