/* score 260 - near miss, registers or instruction order differ */
#include "common.h"

#pragma cc 991111-01
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    s32 colour;
} S224FC0Vertex;
typedef struct  {
    s16 size;
    s16 distance;
    s16 alpha;
    u16 flags;
} S224FC0Flare;
extern s16 gFldLensFlareMask;
extern s16 gFldLensFlareLevel;
extern f32 D_0023B200;
extern f32 gFldLensFlareDefaultDistance;
extern f32 gFldLensFlareDistance;
extern f32 gFldLensFlareAngle;
extern S224FC0Flare gFldLensFlareColors[8];

void FldLensFlareDraw(void) {
    S224FC0Vertex quad[4];
    f32 sine;
    f32 cosine;
    f32 scale;
    f32 fade;
    s32 i;
    S224FC0Flare *flare;
    if (gFldLensFlareMask != 0) {
        sine = ((f32 (*)(s32)) (*((s32 *) 0x100598)))(((-gFldLensFlareAngle) * 65536.0) / 360.0);
        cosine = ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(((-gFldLensFlareAngle) * 65536.0) / 360.0);
        scale = (gFldLensFlareDistance / gFldLensFlareDefaultDistance) * D_0023B200;
        quad[0].z = 4.0f;
        quad[0].s = 0.0f;
        quad[0].t = 0.0f;
        quad[1].z = 4.0f;
        quad[1].s = 0.0f;
        quad[1].t = 1.0f;
        quad[2].z = 4.0f;
        quad[2].s = 1.0f;
        quad[2].t = 0.0f;
        quad[3].z = 4.0f;
        quad[3].s = 1.0f;
        quad[3].t = 1.0f;
        ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(1, 0xA);
        fade = gFldLensFlareLevel / 255.0f;
        for (i = 0, flare = gFldLensFlareColors; i < 8; i++, flare++) {
            f32 r;
            f32 x;
            f32 y;
            f32 h;
            s32 colour;
            if ((gFldLensFlareMask >> i) & 1) {
                if (flare->flags & 1) {
                    r = flare->distance / scale;
                } else {
                    r = flare->distance * scale;
                }
                x = (r * sine) - (cosine * 0.0f);
                y = (r * cosine) + (sine * 0.0f);
                x += 319.0f;
                y += 239.0f;
                colour = (s32) (flare->alpha * fade);
                colour = (colour << 24) + 0xFFFFFF;
                h = flare->size;
                quad[0].x = x - h;
                quad[0].y = y - h;
                quad[0].colour = colour;
                quad[1].x = x - h;
                quad[1].y = y + h;
                quad[1].colour = colour;
                quad[2].x = x + h;
                quad[2].y = y - h;
                quad[2].colour = colour;
                quad[3].x = x + h;
                quad[3].y = y + h;
                quad[3].colour = colour;
                ((void (*)(S224FC0Vertex *, s32, s32, s32)) (*((s32 *) 0x10061C)))(quad, 4, 0x2002 + i, 1);
            }
        }
        ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(0, 8);
        ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(1, 6);
    }
}
