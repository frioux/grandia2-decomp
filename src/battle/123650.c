#include "common.h"
#include "battle.h"
#include "btl_actor.h"

typedef struct {
    u32 flags;
    f32 value;
    f32 step;
    f32 floor;
} Fade16D720;

extern Fade16D720 btlLightFade;
extern f32 btlLightDimScale;
extern f32 btlFogBrightness;
extern s32 btlFogPending;
extern void EnvSkySetBrightness(f32);

/* Steps a fade between a floor and full. */
void EnvLightFadeUpdate(void) {
    if (btlLightFade.step != 0.0f) {
        btlLightFade.value += btlLightFade.step;
        if (btlLightFade.value >= 1.0f) {
            btlLightFade.value = 1.0f;
            btlLightFade.step = 0.0f;
        } else if (btlLightFade.value <= btlLightFade.floor) {
            btlLightFade.value = btlLightFade.floor;
            btlLightFade.step = 0.0f;
        }
        btlLightDimScale = btlLightFade.value * 0.6f + 0.4f;
        if (!(btlLightFade.flags & 0x10)) {
            EnvSkySetBrightness(btlLightFade.value * 0.65f + 0.35f);
            btlFogBrightness = btlLightFade.value;
            btlFogPending = 2;
        }
    }
}
