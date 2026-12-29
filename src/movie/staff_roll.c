/* unpadded rodata */
#include "common.h"
#include "movie_player.h"
#include "slots.h"

/* The staff roll drawn over the movie numbered gStaffRollMovie. */

extern StaffRollLine gStaffRollLines[];
extern NJS_TEXANIM gStaffRollTexAnims[];
extern NJS_SPRITE gStaffRollSprite;
extern StaffRollArgb gStaffRollColor;

static inline void setLineSprite(f32 x, f32 y, f32 texture) {
    gStaffRollSprite.ang = 0;
    gStaffRollSprite.sy = gStaffRollSprite.sx = 1.0f;
    gStaffRollSprite.p.x = x;
    gStaffRollSprite.p.y = y;
    gStaffRollSprite.tlist = (NJS_TEXLIST *)gMovieTexList;
    gStaffRollSprite.tanim = &gStaffRollTexAnims[(u16)texture];
}

/* steps each line's fade by the movie's clock and draws the visible ones */
void StaffRollDraw(void) {
    s32 samples;
    s32 rate;
    s32 hours;
    s32 minutes;
    s32 seconds;
    s32 centis;
    s32 time;
    s32 i;
    s32 draw;

    if (gMoviePlayer != NULL && gMovieTable.movies[gMovieIndex].id == gStaffRollMovie) {
        gMoviePlayer->vtbl->getTime(gMoviePlayer, &samples, &rate);
        MovieSplitTime(rate, samples, &hours, &minutes, &seconds, &centis);
        time = minutes * 6000 + seconds * 100 + centis;
        for (i = 0; i < 40 && gStaffRollLines[i].state != -1; i++) {
            draw = 0;
            switch (gStaffRollLines[i].state) {
            case 0:
                if (time >= gStaffRollLines[i].start) {
                    gStaffRollLines[i].state = 1;
                    gStaffRollLines[i].alpha = 0.0f;
                }
                break;
            case 1:
                gStaffRollLines[i].alpha += gStaffRollLines[i].fadeIn;
                if (1.0f <= gStaffRollLines[i].alpha) {
                    gStaffRollLines[i].alpha = 1.0f;
                    gStaffRollLines[i].state = 2;
                }
                draw = 1;
                break;
            case 2:
                if (time >= gStaffRollLines[i].end) {
                    gStaffRollLines[i].state = 3;
                }
                draw = 1;
                break;
            case 3:
                gStaffRollLines[i].alpha -= gStaffRollLines[i].fadeOut;
                if (gStaffRollLines[i].alpha <= 0.0f) {
                    gStaffRollLines[i].alpha = 0.0f;
                    gStaffRollLines[i].state = 4;
                }
                draw = 1;
                break;
            case 4:
                gStaffRollLines[i].state = 5;
                break;
            }
            if (draw) {
                setLineSprite(gStaffRollLines[i].x, gStaffRollLines[i].y, gStaffRollLines[i].texture);
                /* matching quirk: the slots read through an s32 keep the addresses in registers */
                ((void (*)(s32))(*((s32 *)njControl3DSlot)))(4);
                ((void (*)(u32, s32))(*((s32 *)njSetConstantAttrSlot)))(0xFFFFFFFFu, 0x100000);
                gStaffRollColor.a = gStaffRollLines[i].alpha;
                gStaffRollColor.r = gStaffRollColor.g = gStaffRollColor.b = 1.0f;
                ((void (*)(StaffRollArgb *))(*((s32 *)njSetConstantMaterialSlot)))(&gStaffRollColor);
                ((void (*)(NJS_SPRITE *, f32, s32, s32))(*((s32 *)njDrawSprite2DSlot)))(&gStaffRollSprite, 0.0f, 0, 0x22);
                ((void (*)(s32))(*((s32 *)njControl3DSlot)))(0);
            }
        }
    }
}
