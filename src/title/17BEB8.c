#include "common.h"
#include "slots.h"

extern s32 titleTexList;
extern s32 D_00187C50;
extern s32 titleTextTexList;

void CardFreeTextures(void) {
    (*(s32 (**)(s32 *))njReleaseTextureSlot)(&titleTexList);
    (*(s32 (**)(s32 *))njReleaseTextureSlot)(&D_00187C50);
    (*(s32 (**)(s32 *))njReleaseTextureSlot)(&titleTextTexList);
}
