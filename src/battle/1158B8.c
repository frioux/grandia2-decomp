#include "common.h"
#include "slots.h"

void BtlScreenFxRelease(void) {
}

typedef struct  {
    u8 data[0x30];
} Image001158C0;
typedef struct  {
    Image001158C0 *image;
    s32 unk4;
} Texture001158C0;
extern u8 D_16CBD8[];
extern Texture001158C0 btlScreenFxTexList;
extern s32 btlScreenFxMode;
extern s32 *btlScreenEffectFade;
extern s32 *BattleAlloc(s32);

void BtlScreenFxStart(s32 mode) {
    Image001158C0 image;
    s32 *buffer;
    buffer = ((s32 *(*)(s32)) *(s32 *)memAllocSlot)(0x100000);
    *buffer = 0;
    ((void (*)(void *, s32 *, s32, s32, s32)) *(s32 *)njSetTextureInfoSlot)(&image, buffer, 0x901, 0x400, 0x200);
    ((s32 (*)(void *, void *, s32, s32)) *(s32 *)njSetTextureNameSlot)(D_16CBD8, &image, 0xFF, 0x40800000);
    btlScreenFxTexList.image = (Image001158C0 *) D_16CBD8;
    btlScreenFxTexList.unk4 = 1;
    ((s32 (*)(Texture001158C0 *)) *(s32 *)njLoadTextureSlot)(&btlScreenFxTexList);
    ((void (*)(s32 *)) *(s32 *)memFreeSlot)(buffer);
    btlScreenFxMode = mode;
    if (mode == 1) {
        btlScreenEffectFade = BattleAlloc(8);
        *btlScreenEffectFade = 0;
    }
}
