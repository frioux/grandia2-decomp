#include "common.h"
#include "slots.h"

extern s32 titleCardTexList;
extern s32 titleCardTextTexList;
extern s32 titleTextTexList;

void CardFreeTextures(void) {
    (*(s32 (**)(s32 *))njReleaseTextureSlot)(&titleCardTexList);
    (*(s32 (**)(s32 *))njReleaseTextureSlot)(&titleCardTextTexList);
    (*(s32 (**)(s32 *))njReleaseTextureSlot)(&titleTextTexList);
}
